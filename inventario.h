#ifndef INVENTARIO_H
#define INVENTARIO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Estructura principal para los Productos
typedef struct Producto {
    int id;
    char nombre[50];
    int stock;
    float precioBase;
    float precioFinal;
    char tipoIVA[10]; // "0%", "12%", "15%", "EXENTO"
    struct Producto* siguiente;
} Producto;

// Estructura para el Historial de Movimientos
typedef struct Movimiento {
    int idProducto;
    char tipo[20];    // "COMPRA" o "AJUSTE"
    int cantidad;
    char fecha[11];   // "DD/MM/AAAA" (Tiene espacio exacto para 10 caracteres + '\0')
} Movimiento;

// Estructura para el respaldo del ultimo cambio masivo de IVA (permite revertir)
typedef struct {
    int idProducto;
    char tipoIVAAnterior[10];
} BackupIVA;

// --- FUNCIONES DEL MÓDULO INVENTARIO ---
void registrarProducto();
void editarProducto();
void eliminarProducto();
void listarProductos();

// --- SUBMENU Y GESTION MASIVA DE IVA ---
void menuEditarProducto();          // submenu: edicion individual + opciones de IVA
void cambiarIvaTodos();             // cambia el IVA de TODOS los productos
void cambiarIvaVarios();            // cambia el IVA de una lista de IDs especificos
void revertirUltimoIva();           // revierte el ultimo cambio masivo de IVA

// --- FUNCIONES DE MOVIMIENTOS E HISTÓRICO ---
void registrarMovimiento(int id, const char* tipo, int cant);
void mostrarHistorico();

// --- MÓDULO UTILIDADES (Validaciones y Redondeos) ---
int validarEntero(const char* mensaje);
float validarFloat(const char* mensaje);
float redondearDosDecimales(float valor);

#endif