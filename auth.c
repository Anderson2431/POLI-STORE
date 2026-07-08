#include "auth.h"
#include <stdio.h>
#include <string.h>

void inicializarUsuarios() {
    //si el archivo ya existe, no se vuelve a crear (para no borrar cuentas nuevas)
    FILE* arch = fopen("usuarios.dat", "rb");
    if (arch != NULL) {
        fclose(arch);
        return;
    }

    arch = fopen("usuarios.dat", "wb");
    if (arch == NULL) return;

    //cuentas por defecto
    Usuario admin = {"admin", "admin123", ROL_ADMIN};
    Usuario caja  = {"caja",  "caja123",  ROL_CAJA};

    fwrite(&admin, sizeof(Usuario), 1, arch);
    fwrite(&caja, sizeof(Usuario), 1, arch);
    fclose(arch);
}

int iniciarSesion(char* nombreUsuarioLogueado) {
    char usuarioIngresado[20];
    char claveIngresada[20];
    int intentos = 0;

    while (intentos < 3) {
        printf("\n======================================\n");
        printf("   INICIO DE SESION - POLI TECH STORE   \n");
        printf("======================================\n");

        printf("Usuario: ");
        fgets(usuarioIngresado, sizeof(usuarioIngresado), stdin);
        usuarioIngresado[strcspn(usuarioIngresado, "\n")] = 0;

        printf("Clave: ");
        fgets(claveIngresada, sizeof(claveIngresada), stdin);
        claveIngresada[strcspn(claveIngresada, "\n")] = 0;

        FILE* arch = fopen("usuarios.dat", "rb");
        if (arch == NULL) {
            printf("Error: no se pudo acceder al sistema de usuarios.\n");
            return 0;
        }

        Usuario u;
        while (fread(&u, sizeof(Usuario), 1, arch)) {
            if (strcmp(u.usuario, usuarioIngresado) == 0 && strcmp(u.clave, claveIngresada) == 0) {
                strcpy(nombreUsuarioLogueado, u.usuario);
                fclose(arch);
                return u.rol;
            }
        }
        fclose(arch);

        intentos++;
        printf("Usuario o clave incorrectos. Intento %d de 3.\n", intentos);
    }

    printf("Numero maximo de intentos alcanzado. Saliendo del sistema...\n");
    return 0;
}
