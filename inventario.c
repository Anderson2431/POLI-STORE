#include "inventario.h"

// --- MÓDULO UTILIDADES ---
int validarEntero(const char* mensaje) {
    int valor;
    char subcadena[100];
    while (1) {
        printf("%s", mensaje);
        if (fgets(subcadena, sizeof(subcadena), stdin)) {
            if (sscanf(subcadena, "%d", &valor) == 1 && valor >= 0) {
                return valor;
            }
        }
        printf("Error: Ingrese un numero entero valido y positivo.\n");
    }
}

float validarFloat(const char* mensaje) {
    float valor;
    char subcadena[100];
    while (1) {
        printf("%s", mensaje);
        if (fgets(subcadena, sizeof(subcadena), stdin)) {
            if (sscanf(subcadena, "%f", &valor) == 1 && valor >= 0.0) {
                return valor;
            }
        }
        printf("Error: Ingrese un valor numerico valido y positivo.\n");
    }
}

float redondearDosDecimales(float valor) {
    return ((int)(valor * 100.0 + 0.5)) / 100.0;
}

// --- LOGICA DE IVA ---
float calcularPrecioFinal(float precioBase, const char* tipoIVA) {
    float factor = 1.0;
    if (strcmp(tipoIVA, "12%") == 0) factor = 1.12;
    else if (strcmp(tipoIVA, "15%") == 0) factor = 1.15;
    return redondearDosDecimales(precioBase * factor);
}

// HISTORIAL DE MOVIMIENTOS
void registrarMovimiento(int id, const char* tipo, int cant) {
    FILE* arch = fopen("historico.dat", "ab");
    if (arch == NULL) return;
    
    Movimiento mov;
    mov.idProducto = id;
    strcpy(mov.tipo, tipo);
    mov.cantidad = cant;
    
    //OBTENER FECHA ACTUAL DEL SISTEMA
    time_t tiempoActual;
    struct tm *infoTiempo;
    
    time(&tiempoActual);                 
    infoTiempo = localtime(&tiempoActual);  // Lo convierte a la estructura de tiempo local
    
    // Formatea de forma segura como DD/MM/AAAA 
    strftime(mov.fecha, sizeof(mov.fecha), "%d/%m/%Y", infoTiempo);
    // ----------------------------------------
    
    fwrite(&mov, sizeof(Movimiento), 1, arch);
    fclose(arch);
}

void mostrarHistorico() {
    FILE* arch = fopen("historico.dat", "rb");
    if (arch == NULL) {
        printf("\n[Info] No hay movimientos registrados en el historico.\n");
        return;
    }
    
    Movimiento mov;
    printf("\n==================================================\n");
    printf("        EVIDENCIA 3: HISTORICO DE MOVIMIENTOS     \n");
    printf("==================================================\n");
    while (fread(&mov, sizeof(Movimiento), 1, arch)) {
        printf("ID Prod: %d | Accion: %s | Cantidad: %d | Fecha: %s\n", 
               mov.idProducto, mov.tipo, mov.cantidad, mov.fecha);
    }
    printf("==================================================\n");
    fclose(arch);
}

// --- GESTIÓN DE PRODUCTOS (ARCHIVOS BINARIOS) ---
void registrarProducto() {
    FILE* arch = fopen("productos.dat", "ab");
    if (arch == NULL) return;

    Producto p;
    char buffer[100];
    char opcIVA;

    printf("\n--- REGISTRAR NUEVO PRODUCTO ---\n");

    // Se muestra el inventario actual para que el usuario vea que IDs ya estan en uso
    listarProductos();

    p.id = validarEntero("Ingrese ID del producto: ");
    
    printf("Ingrese nombre del producto: ");
    fgets(p.nombre, sizeof(p.nombre), stdin);
    p.nombre[strcspn(p.nombre, "\n")] = 0; // Limpiar salto de linea

    p.stock = validarEntero("Ingrese stock inicial: ");
    p.precioBase = validarFloat("Ingrese precio base: ");

    printf("Seleccione IVA (1: 0%%, 2: 12%%, 3: 15%%, 4: Exento): ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &opcIVA);

    if (opcIVA == '2') strcpy(p.tipoIVA, "12%");
    else if (opcIVA == '3') strcpy(p.tipoIVA, "15%");
    else if (opcIVA == '4') strcpy(p.tipoIVA, "EXENTO");
    else strcpy(p.tipoIVA, "0%");

    p.precioFinal = calcularPrecioFinal(p.precioBase, p.tipoIVA);
    p.siguiente = NULL;

    fwrite(&p, sizeof(Producto), 1, arch);
    fclose(arch);

    // Registrar en el histórico como ajuste/carga inicial
    registrarMovimiento(p.id, "AJUSTE INICIAL", p.stock);
    printf("¡Producto registrado con exito y guardado en archivos binarios!\n");
}

void editarProducto() {
    FILE* arch = fopen("productos.dat", "rb+");
    if (arch == NULL) {
        printf("No hay productos registrados.\n");
        return;
    }

    // Se muestra el inventario actual para que el usuario vea los IDs disponibles
    listarProductos();

    int idBuscar = validarEntero("\nIngrese el ID del producto a editar: ");
    Producto p;
    int encontrado = 0;
    long posicion;

    while (fread(&p, sizeof(Producto), 1, arch)) {
        if (p.id == idBuscar) {
            encontrado = 1;
            posicion = ftell(arch) - sizeof(Producto);
            
            printf("\n[Producto Encontrado] Nombre actual: %s\n", p.nombre);
            int nuevoStock = validarEntero("Ingrese NUEVO stock (modificacion de stock): ");
            
            // Si el stock cambió, registramos el movimiento
            if (nuevoStock != p.stock) {
                registrarMovimiento(p.id, "AJUSTE STOCK", nuevoStock - p.stock);
                p.stock = nuevoStock;
            }

            p.precioBase = validarFloat("Ingrese NUEVO precio base: ");
            p.precioFinal = calcularPrecioFinal(p.precioBase, p.tipoIVA);

            fseek(arch, posicion, SEEK_SET);
            fwrite(&p, sizeof(Producto), 1, arch);
            break;
        }
    }
    fclose(arch);

    if (encontrado) printf("¡Producto actualizado correctamente!\n");
    else printf("Producto con ID %d no encontrado.\n", idBuscar);
}

void eliminarProducto() {
    FILE* arch = fopen("productos.dat", "rb");
    if (arch == NULL) {
        printf("No hay productos registrados.\n");
        return;
    }

    // Se muestra el inventario actual para que el usuario vea los IDs disponibles
    listarProductos();

    int idBuscar = validarEntero("\nIngrese el ID del producto a eliminar: ");
    FILE* temporal = fopen("temporal.dat", "wb");
    
    Producto p;
    int encontrado = 0;

    while (fread(&p, sizeof(Producto), 1, arch)) {
        if (p.id == idBuscar) {
            encontrado = 1;
            registrarMovimiento(p.id, "ELIMINADO", -p.stock);
        } else {
            fwrite(&p, sizeof(Producto), 1, temporal);
        }
    }
    fclose(arch);
    fclose(temporal);

    remove("productos.dat");
    rename("temporal.dat", "productos.dat");

    if (encontrado) printf("¡Producto eliminado del archivo binario con exito!\n");
    else printf("Producto con ID %d no encontrado.\n", idBuscar);
}
// GESTIÓN MASIVA DE IVA 

// Pide al usuario el nuevo IVA a aplicar 
void pedirTipoIva(char* destino) {
    char buffer[100];
    char opcIVA;

    printf("Seleccione el NUEVO IVA (1: 0%%, 2: 12%%, 3: 15%%, 4: Exento): ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &opcIVA);

    if (opcIVA == '2') strcpy(destino, "12%");
    else if (opcIVA == '3') strcpy(destino, "15%");
    else if (opcIVA == '4') strcpy(destino, "EXENTO");
    else strcpy(destino, "0%");
}

// Revisa si ya existe un respaldo de IVA pendiente de revertir.
// Si existe, le da a elegir al usuario que hacer antes de continuar.
// Devuelve 1 si se puede continuar con el nuevo cambio, 0 si se cancela.
int manejarConflictoBackup() {
    FILE* backup = fopen("backup_iva.dat", "rb");
    if (backup == NULL) return 1; // no hay ningun respaldo pendiente
    fclose(backup);

    printf("\n[Aviso] Ya existe un cambio de IVA pendiente de revertir.\n");
    printf("1. Revertir el cambio anterior antes de continuar\n");
    printf("2. Descartar el respaldo anterior y continuar con el nuevo cambio\n");
    printf("3. Cancelar esta operacion\n");
    int opc = validarEntero("Seleccione una opcion: ");

    if (opc == 1) {
        revertirUltimoIva();
        return 1; // ya se reviritio, ahora si se puede continuar
    } else if (opc == 2) {
        remove("backup_iva.dat");
        return 1;
    }
    printf("Operacion cancelada.\n");
    return 0;
}

// Cambia el IVA de TODOS los productos del inventario
void cambiarIvaTodos() {
    if (!manejarConflictoBackup()) return;

    FILE* arch = fopen("productos.dat", "rb+");
    if (arch == NULL) {
        printf("No hay productos registrados.\n");
        return;
    }

    printf("\n--- CAMBIAR IVA A TODOS LOS PRODUCTOS ---\n");
    char nuevoIva[10];
    pedirTipoIva(nuevoIva);

    FILE* backup = fopen("backup_iva.dat", "wb");
    Producto p;
    long pos;
    int contador = 0;

    while (fread(&p, sizeof(Producto), 1, arch)) {
        pos = ftell(arch) - sizeof(Producto);

        // Guardamos el IVA anterior en el respaldo antes de sobreescribir
        BackupIVA b;
        b.idProducto = p.id;
        strcpy(b.tipoIVAAnterior, p.tipoIVA);
        fwrite(&b, sizeof(BackupIVA), 1, backup);

        strcpy(p.tipoIVA, nuevoIva);
        p.precioFinal = calcularPrecioFinal(p.precioBase, p.tipoIVA);

        fseek(arch, pos, SEEK_SET);
        fwrite(&p, sizeof(Producto), 1, arch);
        fseek(arch, pos + sizeof(Producto), SEEK_SET); // regresa a la posicion de lectura

        registrarMovimiento(p.id, "AJUSTE IVA", 0);
        contador++;
    }

    fclose(backup);
    fclose(arch);

    printf("\n¡IVA actualizado a %s en %d producto(s)!\n", nuevoIva, contador);
    printf("Puedes revertir este cambio desde la opcion 4 de este submenu.\n");
}

// Cambia el IVA de una lista de productos especificos (por ID)
void cambiarIvaVarios() {
    if (!manejarConflictoBackup()) return;

    int ids[100];
    int cantidadIds = 0;
    char continuar = 's';

    printf("\n--- CAMBIAR IVA A VARIOS PRODUCTOS ---\n");
    while (continuar == 's' && cantidadIds < 100) {
        ids[cantidadIds] = validarEntero("Ingrese el ID del producto: ");
        cantidadIds++;

        printf("¿Desea agregar otro ID? (s = si / n = no): ");
        char buffer[10];
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &continuar);
    }

    FILE* arch = fopen("productos.dat", "rb+");
    if (arch == NULL) {
        printf("No hay productos registrados.\n");
        return;
    }

    char nuevoIva[10];
    pedirTipoIva(nuevoIva);

    FILE* backup = fopen("backup_iva.dat", "wb");
    Producto p;
    long pos;
    int actualizados = 0;

    while (fread(&p, sizeof(Producto), 1, arch)) {
        pos = ftell(arch) - sizeof(Producto);

        int coincide = 0;
        for (int i = 0; i < cantidadIds; i++) {
            if (ids[i] == p.id) { coincide = 1; break; }
        }

        if (coincide) {
            BackupIVA b;
            b.idProducto = p.id;
            strcpy(b.tipoIVAAnterior, p.tipoIVA);
            fwrite(&b, sizeof(BackupIVA), 1, backup);

            strcpy(p.tipoIVA, nuevoIva);
            p.precioFinal = calcularPrecioFinal(p.precioBase, p.tipoIVA);

            fseek(arch, pos, SEEK_SET);
            fwrite(&p, sizeof(Producto), 1, arch);
            fseek(arch, pos + sizeof(Producto), SEEK_SET);

            registrarMovimiento(p.id, "AJUSTE IVA", 0);
            actualizados++;
        }
    }

    fclose(backup);
    fclose(arch);

    if (actualizados == 0) {
        remove("backup_iva.dat"); // no se modifico nada, no dejamos un respaldo vacio
        printf("\nNinguno de los IDs ingresados existe en el inventario.\n");
        return;
    }

    printf("\n¡IVA actualizado a %s en %d de %d ID(s) solicitado(s)!\n", nuevoIva, actualizados, cantidadIds);
    if (actualizados < cantidadIds) {
        printf("Nota: algunos IDs ingresados no existen en el inventario.\n");
    }
    printf("Puedes revertir este cambio desde la opcion 4 de este submenu.\n");
}

// Revierte el ultimo cambio masivo de IVA (ya sea a todos o a varios IDs)
void revertirUltimoIva() {
    FILE* backup = fopen("backup_iva.dat", "rb");
    if (backup == NULL) {
        printf("\n[Info] No hay ningun cambio de IVA pendiente por revertir.\n");
        return;
    }

    FILE* arch = fopen("productos.dat", "rb+");
    if (arch == NULL) {
        printf("No hay productos registrados.\n");
        fclose(backup);
        return;
    }

    BackupIVA b;
    int restaurados = 0;

    while (fread(&b, sizeof(BackupIVA), 1, backup)) {
        Producto p;
        long pos;
        int encontrado = 0;

        fseek(arch, 0, SEEK_SET);
        while (fread(&p, sizeof(Producto), 1, arch)) {
            if (p.id == b.idProducto) {
                encontrado = 1;
                pos = ftell(arch) - sizeof(Producto);

                strcpy(p.tipoIVA, b.tipoIVAAnterior);
                p.precioFinal = calcularPrecioFinal(p.precioBase, p.tipoIVA);

                fseek(arch, pos, SEEK_SET);
                fwrite(&p, sizeof(Producto), 1, arch);
                break;
            }
        }

        if (encontrado) {
            registrarMovimiento(b.idProducto, "AJUSTE IVA", 0);
            restaurados++;
        }
    }

    fclose(backup);
    fclose(arch);
    remove("backup_iva.dat"); // ya se reviritio, se limpia el respaldo

    printf("\n¡Se revirtio el IVA de %d producto(s) a su valor anterior!\n", restaurados);
}

// Submenu de Editar Producto: edicion individual + gestion masiva de IVA
void menuEditarProducto() {
    int opc;
    int regresar = 0;

    do {
        printf("\n======================================\n");
        printf("           EDITAR PRODUCTO            \n");
        printf("======================================\n");
        printf("1. Editar un producto individual (stock/precio)\n");
        printf("2. Cambiar IVA a TODOS los productos\n");
        printf("3. Cambiar IVA a varios productos (por ID)\n");
        printf("4. Revertir al ultimo cambio de IVA\n");
        printf("5. Regresar al Menu Principal\n");

        opc = validarEntero("Seleccione una opcion: ");

        switch (opc) {
            case 1: editarProducto(); break;
            case 2: cambiarIvaTodos(); break;
            case 3: cambiarIvaVarios(); break;
            case 4: revertirUltimoIva(); break;
            case 5: regresar = 1; break;
            default: printf("Opcion no valida.\n");
        }
    } while (!regresar);
}

void listarProductos() {
    FILE* arch = fopen("productos.dat", "rb");
    if (arch == NULL) {
        printf("\nInventario vacio.\n");
        return;
    }

    Producto p;
    printf("\n=======================================================================\n");
    printf("                      EVIDENCIA 1 Y 2: INVENTARIO BASE                 \n");
    printf("=======================================================================\n");
    printf("ID   | Nombre              | Stock | P. Base | IVA    | P. Final \n");
    printf("-----------------------------------------------------------------------\n");
    while (fread(&p, sizeof(Producto), 1, arch)) {
        printf("%-4d | %-19s | %-5d | $%-6.2f | %-6s | $%-6.2f\n", 
               p.id, p.nombre, p.stock, p.precioBase, p.tipoIVA, p.precioFinal);
    }
    printf("=======================================================================\n");
    fclose(arch);
}