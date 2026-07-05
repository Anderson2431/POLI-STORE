#ifndef INVENTARIO_H
#define INVENTARIO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ==========================================
// 1. ESTRUCTURAS DE DATOS (Memoria Dinámica)
// ==========================================

// Estructura para el Producto
typedef struct {
    char codigo[20];
    char nombre[50];
    int stock;
    int stock_minimo;
    float precio_compra;
    float precio_venta;
    char tipo_iva[10]; // "0%", "12%", "15%" o "exento"
} Producto;

// Nodo para la lista enlazada de productos (Punteros)
typedef struct NodoProducto {
    Producto datos;
    struct NodoProducto* siguiente;
} NodoProducto;

// Estructura para el histórico de movimientos
typedef struct {
    char codigo_producto[20];
    char tipo_movimiento[15]; // "COMPRA" o "AJUSTE"
    int cantidad;
    char fecha[11]; // DD/MM/AAAA
} MovimientoInventario;

// ==========================================
// 2. PROTOTIPOS DE LAS FUNCIONES
// ==========================================

// Utilidades (Validaciones)
float redondearDosDecimales(float numero);
int validarTipoIVA(const char* iva);
int esCodigoUnico(NodoProducto* cabecera, const char* codigo);

// Persistencia (Archivos Binarios)
void guardarProductosEnArchivo(NodoProducto* cabecera);
NodoProducto* cargarProductosDesdeArchivo();
void registrarMovimientoInventario(MovimientoInventario mov);

// Gestión de Inventario (Altas, Bajas, Modificaciones)
void agregarProducto(NodoProducto** cabecera, Producto nuevoProd);
int eliminarProducto(NodoProducto** cabecera, const char* codigo);
int modificarStockProducto(NodoProducto* cabecera, const char* codigo, int nuevoStock);

#endif // INVENTARIO_H