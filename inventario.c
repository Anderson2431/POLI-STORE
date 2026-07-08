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

// --- HISTORIAL DE MOVIMIENTOS ---
void registrarMovimiento(int id, const char* tipo, int cant) {
    FILE* arch = fopen("historico.dat", "ab");
    if (arch == NULL) return;
    
    Movimiento mov;
    mov.idProducto = id;
    strcpy(mov.tipo, tipo);
    mov.cantidad = cant;
    
    // --- OBTENER FECHA ACTUAL DEL SISTEMA ---
    time_t tiempoActual;
    struct tm *infoTiempo;
    
    time(&tiempoActual);                  // Obtiene el tiempo Epoch actual
    infoTiempo = localtime(&tiempoActual);  // Lo convierte a la estructura de tiempo local
    
    // Formatea de forma segura como DD/MM/AAAA (ej: 08/07/2026)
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