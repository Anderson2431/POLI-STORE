#include "reportes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ventas.h"

// =======================================================================
// 1. MOTORES DE ORDENAMIENTO
// =======================================================================

// Ordenamiento por Burbuja (Ascendente por Stock)
void ordenamientoBurbujaProductos(Producto* arr, int n) {
    int i, j;
    Producto temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].stock > arr[j + 1].stock) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Ordenamiento Quicksort (Descendente por Unidades Vendidas)
void quicksortProductosVendidos(ProductoVendido* arr, int bajo, int alto) {
    if (bajo < alto) {
        int pivote = arr[alto].cantidadVendida;
        int i = (bajo - 1);

        for (int j = bajo; j < alto; j++) {
            if (arr[j].cantidadVendida > pivote) {
                i++;
                ProductoVendido temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        ProductoVendido temp = arr[i + 1];
        arr[i + 1] = arr[alto];
        arr[alto] = temp;

        int indiceParticion = i + 1;

        quicksortProductosVendidos(arr, bajo, indiceParticion - 1);
        quicksortProductosVendidos(arr, indiceParticion + 1, alto);
    }
}

// =======================================================================
// 2. MOTORES DE BÚSQUEDA
// =======================================================================

// Búsqueda Binaria sobre un arreglo ordenado en memoria
int busquedaBinariaProductos(Producto* arr, int n, int idBuscar) {
    int izquierda = 0;
    int derecha = n - 1;
    
    while (izquierda <= derecha) {
        int medio = izquierda + (derecha - izquierda) / 2;
        
        if (arr[medio].id == idBuscar) return medio; // Encontrado, devuelve el índice
        if (arr[medio].id < idBuscar) izquierda = medio + 1;
        else derecha = medio - 1;
    }
    return -1; // No encontrado
}

// =======================================================================
// 3. COMPONENTE RECURSIVO OBLIGATORIO
// =======================================================================
int contarProductosBajoMinimoRecursivo(Producto* arr, int n) {
    if (n <= 0) return 0; // Caso base
    int cuentaActual = (arr[n - 1].stock <= 5) ? 1 : 0;
    return cuentaActual + contarProductosBajoMinimoRecursivo(arr, n - 1); // Llamada recursiva
}

// =======================================================================
// 4. IMPLEMENTACIÓN DE LOS REPORTES AVANZADOS
// =======================================================================

// Reporte 1: Stock Bajo el Mínimo (Usa Burbuja y Conteo Recursivo)
void reporteStockBajoMinimo() {
    FILE* arch = fopen("productos.dat", "rb");
    if (arch == NULL) {
        printf("\n[Info] No hay productos registrados en el inventario.\n");
        return;
    }

    fseek(arch, 0, SEEK_END);
    int totalProductos = ftell(arch) / sizeof(Producto);
    fseek(arch, 0, SEEK_SET);

    if (totalProductos == 0) {
        printf("\nEl inventario está vacío.\n");
        fclose(arch);
        return;
    }

    Producto* copiaProductos = (Producto*)malloc(totalProductos * sizeof(Producto));
    fread(copiaProductos, sizeof(Producto), totalProductos, arch);
    fclose(arch);

    // Ordenamos primero para la presentación visual
    ordenamientoBurbujaProductos(copiaProductos, totalProductos);

    // Invocamos la recursividad exigida por la rúbrica
    int criticos = contarProductosBajoMinimoRecursivo(copiaProductos, totalProductos);

    printf("\n=======================================================================\n");
    printf("             REPORTE AVANZADO: PRODUCTOS CON STOCK CRÍTICO          \n");
    printf("=======================================================================\n");
    printf(" Alerta: Se detectaron %d producto(s) en nivel critico (<= 5 unidades).\n", criticos);
    printf("-----------------------------------------------------------------------\n");
    printf("ID   | Nombre              | Stock Actual | IVA    | P. Final \n");
    printf("-----------------------------------------------------------------------\n");
    
    for (int i = 0; i < totalProductos; i++) {
        if (copiaProductos[i].stock <= 5) {
            printf("%-4d | %-19s | %-12d | %-6s | $%-6.2f\n", 
                   copiaProductos[i].id, copiaProductos[i].nombre, copiaProductos[i].stock, copiaProductos[i].tipoIVA, copiaProductos[i].precioFinal);
        }
    }
    printf("=======================================================================\n");

    free(copiaProductos);
}

// Reporte 2: Productos Más Vendidos (Usa Quicksort)
void reporteProductosMasVendidos() {
    FILE* archProd = fopen("productos.dat", "rb");
    if (archProd == NULL) {
        printf("\n[Info] No hay productos en el catálogo.\n");
        return;
    }

    fseek(archProd, 0, SEEK_END);
    int totalProductos = ftell(archProd) / sizeof(Producto);
    fseek(archProd, 0, SEEK_SET);

    if (totalProductos == 0) {
        printf("\nInventario base vacío.\n");
        fclose(archProd);
        return;
    }

    ProductoVendido* listaVentas = (ProductoVendido*)malloc(totalProductos * sizeof(ProductoVendido));
    Producto p;
    int i = 0;
    while (fread(&p, sizeof(Producto), 1, archProd)) {
        listaVentas[i].idProducto = p.id;
        strcpy(listaVentas[i].nombre, p.nombre);
        listaVentas[i].cantidadVendida = 0;
        i++;
    }
    fclose(archProd);

    FILE* archVentas = fopen("ventas.dat", "rb");
    if (archVentas == NULL) {
        printf("\n[Info] No se registran facturas de venta todavía.\n");
        free(listaVentas);
        return;
    }

    Venta v;
    while (fread(&v, sizeof(Venta), 1, archVentas)) {
        for (int d = 0; d < v.cantidadDetalles; d++) {
            for (int k = 0; k < totalProductos; k++) {
                if (listaVentas[k].idProducto == v.detalles[d].idProducto) {
                    listaVentas[k].cantidadVendida += v.detalles[d].cantidad;
                    break;
                }
            }
        }
    }
    fclose(archVentas);

    quicksortProductosVendidos(listaVentas, 0, totalProductos - 1);

    printf("\n=======================================================================\n");
    printf("             REPORTE AVANZADO: TOP DISPOSITIVOS MÁS VENDIDOS        \n");
    printf("=======================================================================\n");
    printf("Puesto | ID   | Nombre del Dispositivo    | Unidades Vendidas \n");
    printf("-----------------------------------------------------------------------\n");
    for (int k = 0; k < totalProductos; k++) {
        if (listaVentas[k].cantidadVendida > 0) {
            printf("%-6d | %-4d | %-25s | %-17d\n", 
                   k + 1, listaVentas[k].idProducto, listaVentas[k].nombre, listaVentas[k].cantidadVendida);
        }
    }
    printf("=======================================================================\n");

    free(listaVentas);
}

// Reporte 3: Ventas por Rango de Fechas (Usa Búsqueda Secuencial en archivo)
void reporteVentasPorFecha() {
    char fechaBuscar[11];
    printf("\nIngrese la fecha a consultar (DD/MM/AAAA): ");
    fgets(fechaBuscar, sizeof(fechaBuscar), stdin);
    fechaBuscar[strcspn(fechaBuscar, "\n")] = 0;

    FILE* arch = fopen("ventas.dat", "rb");
    if (arch == NULL) {
        printf("\n[Info] No hay transacciones registradas.\n");
        return;
    }

    Venta v;
    int encontradas = 0;
    float recaudacionDia = 0.0;

    printf("\n=======================================================================\n");
    printf("             REPORTE DE FACTURACIÓN PARA LA FECHA: %s          \n", fechaBuscar);
    printf("=======================================================================\n");
    printf("Num Factura | Cédula Cliente | Productos Adquiridos | Total Pagado \n");
    printf("-----------------------------------------------------------------------\n");

    // Implementación de Búsqueda Secuencial pura sobre archivo binario
    while (fread(&v, sizeof(Venta), 1, arch)) {
        if (strcmp(v.fecha, fechaBuscar) == 0) {
            printf("%-11d | %-14s | %-20d | $%-6.2f\n", 
                   v.idVenta, v.cedulaCliente, v.cantidadDetalles, v.totalPagar);
            recaudacionDia += v.totalPagar;
            encontradas++;
        }
    }
    fclose(arch);

    if (encontradas == 0) {
        printf(" No se encontraron transacciones comerciales en esa fecha.\n");
    } else {
        printf("-----------------------------------------------------------------------\n");
        printf(" TOTAL RECAUDADO EN EL DÍA:                               $%.2f\n", recaudacionDia);
    }
    printf("=======================================================================\n");
}

void exportarInventarioExcel() {
    FILE* archBin = fopen("productos.dat", "rb");
    if (archBin == NULL) {
        printf("\n[Error] No hay datos en el inventario para exportar.\n");
        return;
    }

    FILE* archCsv = fopen("inventario_politech.csv", "w");
    if (archCsv == NULL) {
        printf("\n[Error] No se pudo crear el archivo para Excel.\n");
        fclose(archBin);
        return;
    }

    fprintf(archCsv, "ID;Nombre de Producto;Stock;Precio Base;IVA;Precio Final\n");

    Producto p;
    int contador = 0;
    while (fread(&p, sizeof(Producto), 1, archBin)) {
        fprintf(archCsv, "%d;%s;%d;%.2f;%s;%.2f\n", 
                p.id, p.nombre, p.stock, p.precioBase, p.tipoIVA, p.precioFinal);
        contador++;
    }

    fclose(archBin);
    fclose(archCsv);

    printf("\n=======================================================================\n");
    printf(" ¡EXITO! Se exportaron %d productos a 'inventario_politech.csv'.\n", contador);
    printf(" Nota: Ya puedes abrir este archivo directamente con Microsoft Excel.\n");
    printf("=======================================================================\n");
}

// Reporte: Listar clientes registrados de forma dinámica usando el struct nativo del proyecto
void listarClientesRegistrados() {
    FILE* arch = fopen("clientes.dat", "rb");
    if (arch == NULL) {
        printf("\n[Aviso] No hay clientes registrados en el sistema de garantias aun.\n");
        return;
    }

    printf("\n=========================================================================================\n");
    printf("                               CLIENTES REGISTRADOS (GARANTIAS)                         \n");
    printf("=========================================================================================\n");
    printf("%-5s | %-12s | %-25s | %-30s\n", "Num", "Cedula / RUC", "Nombre Completo", "Correo Electronico");
    printf("-----------------------------------------------------------------------------------------\n");

    Cliente c; // Estructura oficial del proyecto
    char cedulasVistas[100][20];
    int totalClientes = 0;

    // Lee bloques exactos con el tamaño nativo de Cliente
    while (fread(&c, sizeof(Cliente), 1, arch)) {
        // Evitar registros vacíos
        if (strlen(c.cedula) < 9) continue;

        int yaExiste = 0;
        // Filtrar duplicados
        for (int i = 0; i < totalClientes; i++) {
            if (strcmp(cedulasVistas[i], c.cedula) == 0) {
                yaExiste = 1;
                break;
            }
        }
        
        if (!yaExiste && totalClientes < 100) {
            strcpy(cedulasVistas[totalClientes], c.cedula);
            totalClientes++;
            
            // Renderizado dinámico en tiempo real extraído del archivo binario
            printf("%-5d | %-12s | %-25s | %-30s\n", totalClientes, c.cedula, c.nombre, c.correo);
        }
    }

    fclose(arch);

    if (totalClientes == 0) {
        printf(" No se encontraron clientes validos registrados en el sistema.\n");
    }
    printf("=========================================================================================\n");
}