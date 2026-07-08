#include "ventas.h"
#include <time.h>

//funcion para obtener la fecha actual (DD/MM/AAAA)
void obtenerFechaActual(char* cadenaFecha) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(cadenaFecha, 11, "%d/%m/%Y", tm_info);
}

//GESTION DE CLIENTES
void registrarCliente() {
    FILE* arch = fopen("clientes.dat", "ab");
    if (arch == NULL) return;

    Cliente c;
    printf("\n===============================\n");
    printf("REGISTRAR CLIENTE PARA GARANTIA\n");
    printf("===============================\n");
    printf("Ingrese la cedula: ");
    fgets(c.cedula, sizeof(c.cedula), stdin);
    c.cedula[strcspn(c.cedula, "\n")] = 0;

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
    printf("Ingrese cedula del cliente: ");
    fgets(cedulaBuscar, sizeof(cedulaBuscar), stdin);
    cedulaBuscar[strcspn(cedulaBuscar, "\n")] = 0;

    if (!buscarCliente(cedulaBuscar)) {
        printf("El cliente no esta registrado. Registrelo a continuacion:\n");
        registrarCliente();
    }

    //facturacion
    FILE* archVentas = fopen("ventas.dat", "ab");
    if (archVentas == NULL) return;

    Venta v;
    v.idVenta = validarEntero("Ingrese Numero de Factura: "); 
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

        printf("¿Desea agregar otro producto Apple? (s/n): ");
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