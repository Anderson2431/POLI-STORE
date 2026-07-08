#ifndef AUTH_H
#define AUTH_H

//roles del sistema
#define ROL_ADMIN 1
#define ROL_CAJA  2

//estructura de usuario del sistema
typedef struct {
    char usuario[20];
    char clave[20];
    int rol; //1 = ADMIN, 2 = CAJA
} Usuario;

//crear usuarios.dat con cuentas por defecto si aun no existe
void inicializarUsuarios();

//pide usuario/clave, valida contra usuarios.dat
//devuelve el rol (1 o 2) si el login es correcto, o 0 si falla
//el nombre del usuario logueado se guarda en nombreUsuarioLogueado
int iniciarSesion(char* nombreUsuarioLogueado);

#endif