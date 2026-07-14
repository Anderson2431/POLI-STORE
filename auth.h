#ifndef AUTH_H
#define AUTH_H

//roles del sistema
#define ROL_ADMIN      1
#define ROL_CAJA       2
#define ROL_SUPERVISOR 3

//estructura de usuario del sistema
typedef struct {
    char usuario[20];
    char clave[20];
    int rol; //1 = ADMIN, 2 = CAJA, 3 = SUPERVISOR
} Usuario;

//crear usuarios.dat con cuentas por defecto si aun no existe
void inicializarUsuarios();

//muestra el menu inicial para elegir con que tipo de usuario se va a ingresar
//devuelve ROL_ADMIN, ROL_CAJA o ROL_SUPERVISOR segun lo elegido
int seleccionarTipoUsuario();

//lee una clave desde el teclado ocultando los caracteres con asteriscos (*)
//destino: donde se guarda la clave escrita | maxLen: tamaño del arreglo destino
void leerClaveOculta(char* destino, int maxLen);

//pide usuario/clave, valida contra usuarios.dat y que el rol coincida con rolEsperado
//devuelve el rol (1, 2 o 3) si el login es correcto, o 0 si falla
//el nombre del usuario logueado se guarda en nombreUsuarioLogueado
int iniciarSesion(char* nombreUsuarioLogueado, int rolEsperado);

#endif