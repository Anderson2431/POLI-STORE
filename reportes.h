#ifndef REPORTES_H
#define REPORTES_H

#include "inventario.h"
#include "ventas.h"

// Estructura auxiliar para procesar en memoria dinámica los productos más vendidos
typedef struct {
    int idProducto;
    char nombre[50];
    int cantidadVendida;
} ProductoVendido;

// --- FUNCIONES REQUERIDAS DE REPORTE ---
void reporteStockBajoMinimo();
void reporteProductosMasVendidos();

// Algoritmos de ordenamiento obligatorios por la rúbrica
void ordenamientoBurbujaProductos(Producto* arr, int n);
void quicksortProductosVendidos(ProductoVendido* arr, int bajo, int alto);

#endif