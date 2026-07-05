#include "inventario.h"
// ==========================================
// MÓDULO: UTILIDADES (Validaciones)
// ==========================================

float redondearDosDecimales(float numero) {
    return ((int)(numero * 100 + 0.5)) / 100.0;
}

int validarTipoIVA(const char* iva) {
    if (strcmp(iva, "0%") == 0 || strcmp(iva, "12%") == 0 || 
        strcmp(iva, "15%") == 0 || strcmp(iva, "exento") == 0) {
        return 1; 
    }
    return 0; 
}

int esCodigoUnico(NodoProducto* cabecera, const char* codigo) {
    NodoProducto* actual = cabecera;
    while (actual != NULL) {
        if (strcmp(actual->datos.codigo, codigo) == 0) {
            return 0; 
        }
        actual = actual->siguiente; 
    }
    return 1; 
}

// ==========================================
// MÓDULO: PERSISTENCIA (Archivos Binarios)
// ==========================================

void guardarProductosEnArchivo(NodoProducto* cabecera) {
    FILE* archivo = fopen("productos.dat", "wb"); 
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo.\n");
        return;
    }

    NodoProducto* actual = cabecera;
    while (actual != NULL) {
        fwrite(&(actual->datos), sizeof(Producto), 1, archivo);
        actual = actual->siguiente;
    }
    fclose(archivo);
    printf("-> Base de datos guardada en productos.dat.\n");
}

NodoProducto* cargarProductosDesdeArchivo() {
    FILE* archivo = fopen("productos.dat", "rb"); 
    if (archivo == NULL) {
        return NULL; 
    }

    NodoProducto* cabecera = NULL;
    NodoProducto* cola = NULL; 
    Producto prodTemporal;

    while (fread(&prodTemporal, sizeof(Producto), 1, archivo) == 1) {
        NodoProducto* nuevoNodo = (NodoProducto*)malloc(sizeof(NodoProducto));
        if (nuevoNodo == NULL) {
            fclose(archivo);
            return cabecera;
        }
        nuevoNodo->datos = prodTemporal;
        nuevoNodo->siguiente = NULL;

        if (cabecera == NULL) {
            cabecera = nuevoNodo;
            cola = nuevoNodo;
        } else {
            cola->siguiente = nuevoNodo;
            cola = nuevoNodo;
        }
    }
    fclose(archivo);
    return cabecera;
}

void registrarMovimientoInventario(MovimientoInventario mov) {
    FILE* archivo = fopen("historico_inventario.dat", "ab"); 
    if (archivo == NULL) return;
    fwrite(&mov, sizeof(MovimientoInventario), 1, archivo);
    fclose(archivo);
}

// ==========================================
// MÓDULO: GESTIÓN (Punteros Dinámicos)
// ==========================================

void agregarProducto(NodoProducto** cabecera, Producto nuevoProd) {
    NodoProducto* nuevoNodo = (NodoProducto*)malloc(sizeof(NodoProducto));
    nuevoNodo->datos = nuevoProd;
    nuevoNodo->siguiente = NULL;

    if (*cabecera == NULL) {
        *cabecera = nuevoNodo;
    } else {
        NodoProducto* actual = *cabecera;
        while (actual->siguiente != NULL) {
            actual = actual->siguiente;
        }
        actual->siguiente = nuevoNodo;
    }
}

int eliminarProducto(NodoProducto** cabecera, const char* codigo) {
    if (*cabecera == NULL) return 0;

    NodoProducto* actual = *cabecera;
    NodoProducto* anterior = NULL;

    while (actual != NULL && strcmp(actual->datos.codigo, codigo) != 0) {
        anterior = actual;
        actual = actual->siguiente;
    }

    if (actual == NULL) return 0; 

    if (anterior == NULL) {
        *cabecera = actual->siguiente; 
    } else {
        anterior->siguiente = actual->siguiente; 
    }

    free(actual); 
    return 1; 
}

int modificarStockProducto(NodoProducto* cabecera, const char* codigo, int nuevoStock) {
    NodoProducto* actual = cabecera;
    while (actual != NULL) {
        if (strcmp(actual->datos.codigo, codigo) == 0) {
            actual->datos.stock = nuevoStock; 
            return 1; 
        }
        actual = actual->siguiente;
    }
    return 0; 
}