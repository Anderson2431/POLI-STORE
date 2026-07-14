#include <stdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inventario.h"
#include "ventas.h"
#include "auth.h"
#include "reportes.h"

#ifdef _WIN32
#include <windows.h>
#endif

void menuReportes() {
    int opc;
    int regresar = 0;
    
    do {
        printf("\n======================================\n");
        printf("    POLITECH STORE - MODULO REPORTES   \n");
        printf("======================================\n");
        printf("1. Reporte: Productos con Stock Critico (Burbuja)\n");
        printf("2. Reporte: Top Dispositivos Mas Vendidos (Quicksort)\n");
        printf("3. Reporte: Facturacion por Fecha (Busqueda Secuencial)\n");
        printf("4. Exportar Inventario Actual a EXCEL (.csv)\n");
        printf("5. Listar Clientes Registrados de la Tienda\n");
        printf("6. Regresar al Menu Principal\n");
        
        opc = validarEntero("Seleccione una opcion de reporte: ");
        
        switch(opc) {
            case 1: reporteStockBajoMinimo(); break;
            case 2: reporteProductosMasVendidos(); break;
            case 3: reporteVentasPorFecha(); break;
            case 4: exportarInventarioExcel(); break;
            case 5: listarClientesRegistrados(); break;
            case 6: regresar = 1; break;
            default: printf("Opcion no valida.\n");
        }
    } while(!regresar);
}

int main() {
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif

    //asegura que exista el archivo de usuarios con cuentas por defecto
    inicializarUsuarios();

    //menu previo: se elige con que tipo de usuario se va a ingresar
    int tipoUsuarioElegido = seleccionarTipoUsuario();

    char usuarioActual[20];
    int rol = iniciarSesion(usuarioActual, tipoUsuarioElegido);

    if (rol == 0) {
        //si no se pudo autenticar, se termina el programa
        return 0;
    }

    printf("\n¡Bienvenido, %s!\n", usuarioActual);

    int opcion;
    int salir = 0;

    do {
        printf("\n=============================\n");
        printf("    SISTEMA POLI TECH STORE    \n");
        printf("==============================\n");

        if (rol == ROL_ADMIN) {
            //MENU COMPLETO PARA ADMINISTRADOR
            printf("--- MODULO INVENTARIO ---\n");
            printf("1. Registrar Producto (Cargar Stock)\n");
            printf("2. Listar Inventario\n");
            printf("3. Mostrar Historico de Movimientos\n");
            printf("4. Editar Producto\n");
            printf("5. Eliminar Producto\n");
            printf("\n--- MODULO CAJA Y VENTAS ---\n");
            printf("6. Abrir Caja del Dia\n");
            printf("7. Registrar Cliente (Garantia)\n");
            printf("8. Realizar Venta\n");
            printf("9. Cerrar Caja del Dia\n");
            printf("10. Modulo de Reportes Avanzados\n");
            printf("11. Salir del Sistema\n");

            opcion = validarEntero("Seleccione una opcion: ");

            switch(opcion) {
                case 1: registrarProducto(); break;
                case 2: listarProductos(); break;
                case 3: mostrarHistorico(); break;
                case 4: menuEditarProducto(); break;
                case 5: eliminarProducto(); break;
                case 6: abrirCaja(); break;
                case 7: registrarCliente(); break;
                case 8: realizarVenta(); break;
                case 9: cerrarCaja(); break;
                case 10: menuReportes(); break;
                case 11: printf("Saliendo del sistema...\n"); salir = 1; break;
                default: printf("Opcion no valida. Intente de nuevo.\n");
            }

        } else if (rol == ROL_CAJA) {
            //MENU RESTRINGIDO PARA CAJA
            printf("--- MODULO CAJA Y VENTAS ---\n");
            printf("1. Abrir Caja del Dia\n");
            printf("2. Registrar Cliente (Garantia)\n");
            printf("3. Realizar Venta\n");
            printf("4. Cerrar Caja del Dia\n");
            printf("5. Listar Inventario\n");
            printf("\n6. Salir del Sistema\n");

            opcion = validarEntero("Seleccione una opcion: ");

            switch(opcion) {
                case 1: abrirCaja(); break;
                case 2: registrarCliente(); break;
                case 3: realizarVenta(); break;
                case 4: cerrarCaja(); break;
                case 5: listarProductos(); break;
                case 6: printf("Saliendo del sistema...\n"); salir = 1; break;
                default: printf("Opcion no valida. Intente de nuevo.\n");
            }

        } else if (rol == ROL_SUPERVISOR) {
            //MENU RESTRINGIDO PARA SUPERVISOR
            printf("--- MODULO SUPERVISOR ---\n");
            printf("1. Registrar Producto (Cargar Stock)\n");
            printf("2. Listar Inventario\n");
            printf("3. Mostrar Historico de Movimientos\n");
            printf("4. Modulo de Reportes Avanzados\n");
            printf("5. Salir del Sistema\n");

            opcion = validarEntero("Seleccione una opcion: ");

            switch(opcion) {
                case 1: registrarProducto(); break;
                case 2: listarProductos(); break;
                case 3: mostrarHistorico(); break;
                case 4: menuReportes(); break;
                case 5: printf("Saliendo del sistema...\n"); salir = 1; break;
                default: printf("Opcion no valida. Intente de nuevo.\n");
            }
        }

    } while(!salir);

    return 0;
}