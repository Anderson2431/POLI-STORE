#include "reportes.h"
#include <stdio.h>
#include <stdlib.h>

// 1. IMPLEMENTACIÓN DEL ALGORITMO
void ordenamientoBurbujaProductos(Producto* arr, int n) {
    int i, j;
    Producto temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            // Ordenamos de menor a mayor cantidad de stock
            if (arr[j].stock > arr[j + 1].stock) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// 2. REPORTE AVANZADO: STOCK BAJO EL MÍNIMO (Menos de 5 unidades)
void reporteStockBajoMinimo() {
    FILE* arch = fopen("productos.dat", "rb");
    if (arch == NULL) {
        printf("\n[Info] No hay productos registrados en el inventario de POLITECH.\n");
        return;
    }

    // Calcular el número total de productos en el archivo binario
    fseek(arch, 0, SEEK_END);
    long tamanoArchivo = ftell(arch);
    int totalProductos = tamanoArchivo / sizeof(Producto);
    fseek(arch, 0, SEEK_SET);

    if (totalProductos == 0) {
        printf("\nEl inventario de la tienda está vacío.\n");
        fclose(arch);
        return;
    }

    // Aplicar Memoria Dinámica para volcar el archivo binario a un array
    Producto* copiaProductos = (Producto*)malloc(totalProductos * sizeof(Producto));
    if (copiaProductos == NULL) {
        printf("\n[Error] No se pudo asignar memoria dinámica.\n");
        fclose(arch);
        return;
    }

    // Leer los datos del archivo binario al arreglo en memoria
    fread(copiaProductos, sizeof(Producto), totalProductos, arch);
    fclose(arch);

    // Llamar a tu motor de ordenamiento Burbuja
    ordenamientoBurbujaProductos(copiaProductos, totalProductos);

    // Desplegar reporte en pantalla
    printf("\n=======================================================================\n");
    printf("             REPORTE AVANZADO: PRODUCTOS CON STOCK CRÍTICO          \n");
    printf("=======================================================================\n");
    printf("ID   | Nombre              | Stock Actual | IVA    | P. Final \n");
    printf("-----------------------------------------------------------------------\n");
    
    int contados = 0;
    for (int i = 0; i < totalProductos; i++) {
        // Alerta si el stock es menor o igual a 5 unidades
        if (copiaProductos[i].stock <= 5) {
            printf("%-4d | %-19s | %-12d | %-6s | $%-6.2f\n", 
                   copiaProductos[i].id, copiaProductos[i].nombre, copiaProductos[i].stock, copiaProductos[i].tipoIVA, copiaProductos[i].precioFinal);
            contados++;
        }
    }
    
    if (contados == 0) {
        printf(" ¡Felicidades! Todos tus productos tecnológicos en POLITECH tienen stock óptimo.\n");
    }
    printf("=======================================================================\n");

    // LIBERACIÓN OBLIGATORIA DE MEMORIA (Para evitar la pérdida de puntos en la defensa)
    free(copiaProductos);
}