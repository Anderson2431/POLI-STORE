#include "ventas.h"
#include <time.h>
#include <ctype.h>

//funcion para obtener la fecha actual (DD/MM/AAAA)
void obtenerFechaActual(char* cadenaFecha) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(cadenaFecha, 11, "%d/%m/%Y", tm_info);
}

//limpia lo que sobro en stdin para que no arruine la siguiente lectura
void limpiarBufferEntrada(const char* buffer) {
    if (strchr(buffer, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

//valida que la cedula tenga 10 digitos numericos
int cedulaValida(const char* cedula) {
    int len = strlen(cedula);
    if (len != 10) return 0;
    for (int i = 0; i < len; i++) {
        if (!isdigit((unsigned char)cedula[i])) return 0;
    }
    return 1;
}

//revisa en ventas.dat si un numero de factura ya fue usado
int facturaExiste(int numero) {
    FILE* arch = fopen("ventas.dat", "rb");
    if (arch == NULL) return 0; //si no existe el archivo, ningun numero esta usado

    Venta v;
    int existe = 0;
    while (fread(&v, sizeof(Venta), 1, arch)) {
        if (v.idVenta == numero) {
            existe = 1;
            break;
        }
    }
    fclose(arch);
    return existe;
}

//genera un numero de factura aleatorio de 6 digitos que no haya sido usado antes
int generarNumeroFactura() {
    static int semillaInicializada = 0;
    if (!semillaInicializada) {
        srand((unsigned int)time(NULL));
        semillaInicializada = 1;
    }

    int numero;
    do {
        numero = rand() % 900000 + 100000; //rango 100000 - 999999
    } while (facturaExiste(numero));

    return numero;
}

//GESTION DE CLIENTES
void registrarCliente() {
    FILE* arch = fopen("clientes.dat", "ab");
    if (arch == NULL) return;

    Cliente c;
    printf("\n===============================\n");
    printf("REGISTRAR CLIENTE PARA GARANTIA\n");
    printf("===============================\n");

    do {
        printf("Ingrese la cedula (10 digitos): ");
        fgets(c.cedula, sizeof(c.cedula), stdin);
        limpiarBufferEntrada(c.cedula);
        c.cedula[strcspn(c.cedula, "\n")] = 0;

        if (!cedulaValida(c.cedula)) {
            printf("Error: la cedula no es valida. Debe tener exactamente 10 digitos numericos.\n");
        }
    } while (!cedulaValida(c.cedula));

    printf("Ingrese el nombre completo: ");
    fgets(c.nombre, sizeof(c.nombre), stdin);
    c.nombre[strcspn(c.nombre, "\n")] = 0;

    printf("Ingrese el correo electronico: ");
    fgets(c.correo, sizeof(c.correo), stdin);
    c.correo[strcspn(c.correo, "\n")] = 0;

    fwrite(&c, sizeof(Cliente), 1, arch);
    fclose(arch);
    printf("Cliente registrado con exito!\n");
}

int buscarCliente(const char* cedula) {
    FILE* arch = fopen("clientes.dat", "rb");
    if (arch == NULL) return 0;

    Cliente c;
    int encontrado = 0;
    while (fread(&c, sizeof(Cliente), 1, arch)) {
        if (strcmp(c.cedula, cedula) == 0) {
            printf("[Cliente Encontrado] %s (%s)\n", c.nombre, c.correo);
            encontrado = 1;
            break;
        }
    }
    fclose(arch);
    return encontrado;
}

//MODULO DE VENTAS
void realizarVenta() {
    //verificacion de caja abierta
    FILE* archCaja = fopen("caja.dat", "rb");
    if (archCaja == NULL) {
        printf("Error: Debe abrir la caja primero antes de vender.\n");
        return;
    }
    Caja cajaActual;
    fread(&cajaActual, sizeof(Caja), 1, archCaja);
    fclose(archCaja);

    if (cajaActual.estado == 0) {
        printf("Error: La caja para hoy se encuentra CERRADA.\n");
        return;
    }

    //validacion de cliente
    char cedulaBuscar[11];
    printf("\n=========\n");
    printf("NUEVA VENTA\n");
    printf("============\n");

    do {
        printf("Ingrese cedula del cliente (10 digitos, o 0000000000 para Consumidor Final): ");
        fgets(cedulaBuscar, sizeof(cedulaBuscar), stdin);
        limpiarBufferEntrada(cedulaBuscar);
        cedulaBuscar[strcspn(cedulaBuscar, "\n")] = 0;

        if (!cedulaValida(cedulaBuscar)) {
            printf("Error: la cedula no es valida. Debe tener exactamente 10 digitos numericos.\n");
        }
    } while (!cedulaValida(cedulaBuscar));

    if (strcmp(cedulaBuscar, "0000000000") == 0) {
        printf("[Venta registrada a CONSUMIDOR FINAL]\n");
    } else if (!buscarCliente(cedulaBuscar)) {
        printf("El cliente no esta registrado. Registrelo a continuacion:\n");
        registrarCliente();
    }

    //facturacion
    FILE* archVentas = fopen("ventas.dat", "ab");
    if (archVentas == NULL) return;

    Venta v;
    v.idVenta = generarNumeroFactura();
    printf("Numero de Factura generado: %06d\n", v.idVenta);
    obtenerFechaActual(v.fecha);
    
    strcpy(v.cedulaCliente, cedulaBuscar);
    v.cantidadDetalles = 0;
    v.totalPagar = 0.0;

    char continuar = 's';
    while (continuar == 's' && v.cantidadDetalles < 10) {
        int idProdBuscar = validarEntero("Ingrese el ID del dispositivo a vender: ");
        
        FILE* archProd = fopen("productos.dat", "rb+");
        if (archProd == NULL) {
            printf("Error: No hay productos en el inventario.\n");
            break;
        }

        Producto p;
        int prodEncontrado = 0;
        long posicionProducto;

        while (fread(&p, sizeof(Producto), 1, archProd)) {
            if (p.id == idProdBuscar) {
                prodEncontrado = 1;
                posicionProducto = ftell(archProd) - sizeof(Producto); //guardar posicion
                break;
            }
        }

        if (prodEncontrado) {
            printf("[Producto] %s | Stock disponible: %d | Precio con IVA: $%.2f\n", p.nombre, p.stock, p.precioFinal);
            int cantVender = validarEntero("Cantidad a llevar: ");

            if (cantVender > p.stock) {
                printf("Error: Stock insuficiente. No se puede procesar la venta.\n");
            } else {
                //completar detalle de venta
                DetalleVenta dv;
                dv.idProducto = p.id;
                dv.cantidad = cantVender;
                dv.precioUnitario = p.precioFinal;
                dv.subtotal = redondearDosDecimales(cantVender * p.precioFinal);

                v.detalles[v.cantidadDetalles] = dv;
                v.cantidadDetalles++;
                v.totalPagar += dv.subtotal;

                //modificacion del stock 
                p.stock -= cantVender;
                fseek(archProd, posicionProducto, SEEK_SET);
                fwrite(&p, sizeof(Producto), 1, archProd);

                //registro de la modificacion
                registrarMovimiento(p.id, "VENTA", cantVender);
                printf("¡%s agregado al carrito con exito!\n", p.nombre);
            }
        } else {
            printf("Error: El ID del producto no existe en el inventario.\n");
        }
        fclose(archProd); //cerramos el archivo del inventario

        printf("¿Desea agregar otro producto Apple? (s = si / n = no): ");
        char buffer[10];
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &continuar);
    }

    v.totalPagar = redondearDosDecimales(v.totalPagar);
    fwrite(&v, sizeof(Venta), 1, archVentas);
    fclose(archVentas);

    //actualizar efectivo de la caja
    actualizarCaja(v.totalPagar);

    printf("\n==========================================\n");
    printf("   FACTURA EMITIDA (%s) - TOTAL: $%.2f\n", v.fecha, v.totalPagar);
    printf("===========================================\n");

    // --- GENERACIÓN DE FACTURA EN ARCHIVO DE TEXTO .TXT ---
    char nombreArchivoTxt[40];
    sprintf(nombreArchivoTxt, "factura_%06d.txt", v.idVenta);
    FILE* fTxt = fopen(nombreArchivoTxt, "w");
    
    if (fTxt != NULL) {
        fprintf(fTxt, "====================================================\n");
        fprintf(fTxt, "                 POLITECH STORE                     \n");
        fprintf(fTxt, "====================================================\n");
        fprintf(fTxt, "Factura Num:  %06d\n", v.idVenta);
        fprintf(fTxt, "Fecha:        %s\n", v.fecha);
        fprintf(fTxt, "Cliente:      %s\n", v.cedulaCliente);
        fprintf(fTxt, "----------------------------------------------------\n");
        fprintf(fTxt, "ID   | Cant | Precio Unit | Subtotal\n");
        fprintf(fTxt, "----------------------------------------------------\n");
        
        for (int d = 0; d < v.cantidadDetalles; d++) {
            fprintf(fTxt, "%-4d | %-4d | $%-10.2f | $%-8.2f\n", 
                    v.detalles[d].idProducto, 
                    v.detalles[d].cantidad, 
                    v.detalles[d].precioUnitario, 
                    v.detalles[d].subtotal);
        }
        fprintf(fTxt, "----------------------------------------------------\n");
        fprintf(fTxt, "TOTAL A PAGAR:                             $%.2f\n", v.totalPagar);
        fprintf(fTxt, "====================================================\n");
        fprintf(fTxt, "   Gracias por su compra en POLITECH (J-Tech Audio) \n");
        fclose(fTxt);
        printf("[Evidencia] ¡Archivo de texto '%s' generado!\n", nombreArchivoTxt);
    }
} 

//MODULO DE CAJA
void abrirCaja() {
    FILE* arch = fopen("caja.dat", "wb"); //'wb' para reiniciar la caja del dia
    if (arch == NULL) return;

    Caja c;
    
    obtenerFechaActual(c.fecha);
    
    c.montoApertura = validarFloat("Ingrese el monto de apertura de caja (efectivo inicial): $");
    c.ingresosVentas = 0.0;
    c.montoCierre = 0.0;
    c.estado = 1; //1 = abierta

    fwrite(&c, sizeof(Caja), 1, arch);
    fclose(arch);
    printf("¡Caja abierta con exito para la fecha %s!\n", c.fecha);
}

void actualizarCaja(float monto) {
    FILE* arch = fopen("caja.dat", "rb+");
    if (arch == NULL) return;

    Caja c;
    if (fread(&c, sizeof(Caja), 1, arch)) {
        c.ingresosVentas += monto;
        fseek(arch, 0, SEEK_SET); //regresar al inicio del archivo
        fwrite(&c, sizeof(Caja), 1, arch);
    }
    fclose(arch);
}

void cerrarCaja() {
    FILE* arch = fopen("caja.dat", "rb+");
    if (arch == NULL) {
        printf("La caja no ha sido inicializada.\n");
        return;
    }

    Caja c;
    if (fread(&c, sizeof(Caja), 1, arch)) {
        if (c.estado == 0) {
            printf("La caja ya se encuentra cerrada.\n");
            fclose(arch);
            return;
        }

        c.montoCierre = c.montoApertura + c.ingresosVentas;
        c.estado = 0; //cerrada

        fseek(arch, 0, SEEK_SET);
        fwrite(&c, sizeof(Caja), 1, arch);

        printf("\n=========================================\n");
        printf("           REPORTE DE CIERRE DE CAJA       \n");
        printf("=========================================\n");
        printf("Fecha: %s\n", c.fecha);
        printf("Monto Apertura:   $%.2f\n", c.montoApertura);
        printf("Ventas del Dia:   $%.2f\n", c.ingresosVentas);
        printf("Efectivo Total:   $%.2f\n", c.montoCierre);
        printf("=========================================\n");
        printf("¡Caja se cerró correctamente!\n");
    }
    fclose(arch);
}