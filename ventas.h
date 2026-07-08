#ifndef VENTAS_H
#define VENTAS_H

#include "inventario.h"

//estructura de clientes
typedef struct {
    char cedula[11];
    char nombre[50];
    char correo[50]; 
} Cliente;

//detalle de venta
typedef struct {
    int idProducto; 
    int cantidad;
    float precioUnitario;
    float subtotal;
} DetalleVenta;

//estructura de venta
typedef struct {
    int idVenta;   
    char fecha[11]; //DD/MM/AAAA
    char cedulaCliente[11];
    DetalleVenta detalles[10]; //maximo 10 productos por compra
    int cantidadDetalles;
    float totalPagar; //suma de los subtotales
} Venta;

//estructura control de caja
typedef struct {
    char fecha[11];
    float montoApertura;
    float ingresosVentas;
    float montoCierre;
    int estado; //1 = abierta y 0 = cerrada
} Caja;

//funciones
void registrarCliente();
int buscarCliente(const char* cedula); //devuelve 1 si existe, 0 si no existe
int cedulaValida(const char* cedula); //devuelve 1 si tiene exactamente 10 digitos numericos, 0 si no
void limpiarBufferEntrada(const char* buffer); //limpia sobrante del stdin si fgets no llego al '\n'
int facturaExiste(int numero); //devuelve 1 si el numero de factura ya fue usado, 0 si no
int generarNumeroFactura(); //genera un numero de factura aleatorio y unico de 6 digitos
void realizarVenta();
void abrirCaja();
void cerrarCaja();
void actualizarCaja(float monto);

#endif