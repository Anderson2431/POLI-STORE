#include "auth.h"
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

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
    Usuario admin      = {"admin",      "admin2026",      ROL_ADMIN};
    Usuario caja       = {"caja",       "caja2026",       ROL_CAJA};
    Usuario supervisor = {"supervisor", "supervisor2026", ROL_SUPERVISOR};

    fwrite(&admin, sizeof(Usuario), 1, arch);
    fwrite(&caja, sizeof(Usuario), 1, arch);
    fwrite(&supervisor, sizeof(Usuario), 1, arch);
    fclose(arch);
}

//menu previo al login: permite elegir con que tipo de usuario se va a ingresar
int seleccionarTipoUsuario() {
    int opcion;
    char buffer[100];

    while (1) {
        printf("\n======================================\n");
        printf("   POLI TECH STORE - ACCESO AL SISTEMA  \n");
        printf("======================================\n");
        printf("Seleccione el tipo de usuario con el que desea ingresar:\n");
        printf("1. Administrador\n");
        printf("2. Caja\n");
        printf("3. Supervisor\n");
        printf("Opcion: ");

        if (fgets(buffer, sizeof(buffer), stdin) && sscanf(buffer, "%d", &opcion) == 1) {
            if (opcion == 1) return ROL_ADMIN;
            if (opcion == 2) return ROL_CAJA;
            if (opcion == 3) return ROL_SUPERVISOR;
        }
        printf("Opcion no valida. Intente de nuevo.\n");
    }
}

//lee una clave desde el teclado mostrando '*' en vez del caracter real
void leerClaveOculta(char* destino, int maxLen) {
    int i = 0;
    int ch;

#ifdef _WIN32
    while (1) {
        ch = _getch();
        if (ch == '\r' || ch == '\n') { 
            break;
        } else if (ch == '\b') {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (i < maxLen - 1 && ch >= 32 && ch <= 126) { //caracter imprimible
            destino[i++] = (char)ch;
            printf("*");
        }
    }
#else
    struct termios anterior, nueva;
    tcgetattr(STDIN_FILENO, &anterior);
    nueva = anterior;
    nueva.c_lflag &= ~(ICANON | ECHO); // desactiva modo canonico y el eco automatico
    tcsetattr(STDIN_FILENO, TCSANOW, &nueva);

    while (1) {
        ch = getchar();
        if (ch == '\n' || ch == '\r') { 
            break;
        } else if (ch == 127 || ch == '\b') { 
            if (i > 0) {
                i--;
                printf("\b \b");
                fflush(stdout);
            }
        } else if (i < maxLen - 1 && ch >= 32 && ch <= 126) { //caracter imprimible
            destino[i++] = (char)ch;
            printf("*");
            fflush(stdout);
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &anterior); //restaura el terminal a su modo normal
#endif

    destino[i] = '\0';
    printf("\n");
}

int iniciarSesion(char* nombreUsuarioLogueado, int rolEsperado) {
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
        leerClaveOculta(claveIngresada, sizeof(claveIngresada));

        FILE* arch = fopen("usuarios.dat", "rb");
        if (arch == NULL) {
            printf("Error: no se pudo acceder al sistema de usuarios.\n");
            return 0;
        }

        Usuario u;
        int encontrado = 0;
        while (fread(&u, sizeof(Usuario), 1, arch)) {
            if (strcmp(u.usuario, usuarioIngresado) == 0 && strcmp(u.clave, claveIngresada) == 0) {
                encontrado = 1;
                break;
            }
        }
        fclose(arch);

        if (encontrado) {
            if (u.rol == rolEsperado) {
                strcpy(nombreUsuarioLogueado, u.usuario);
                return u.rol;
            } else {
                printf("Error: esas credenciales no corresponden al tipo de usuario seleccionado.\n");
            }
        } else {
            printf("Usuario o clave incorrectos.\n");
        }

        intentos++;
        printf("Intento %d de 3.\n", intentos);
    }

    printf("Numero maximo de intentos alcanzado. Saliendo del sistema...\n");
    return 0;
}