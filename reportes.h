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
void reporteVentasPorFecha(); // Reporte con búsqueda secuencial
void exportarInventarioExcel();

// --- ALGORITMOS DE ORDENAMIENTO ---
void ordenamientoBurbujaProductos(Producto* arr, int n);
void quicksortProductosVendidos(ProductoVendido* arr, int bajo, int alto);

// --- ALGORITMOS DE BÚSQUEDA ---
int busquedaBinariaProductos(Producto* arr, int n, int idBuscar);

// --- COMPONENTE RECURSIVO ---
int contarProductosBajoMinimoRecursivo(Producto* arr, int n);

void listarClientesRegistrados();

#endif