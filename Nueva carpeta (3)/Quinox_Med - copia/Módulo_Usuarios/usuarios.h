
#ifndef USUARIOS_H
#define USUARIOS_H

typedef enum { ROL_ADMIN=1, ROL_DOCTOR=2, ROL_PACIENTE=3 } Rol;
typedef enum { ESP_NINGUNA=0, ESP_OFTALMOLOGIA=1, ESP_CARDIOLOGIA=2, ESP_ANESTESIOLOGIA=3, ESP_GENETICA=4 } Especialidad;

typedef struct {
    char username[32];
    char password[32];
    Rol  rol;
    char cedula[16];        // solo paciente
    char codigoMedico[10];  // solo doctor
    Especialidad especialidad; // solo doctor
} Usuario;

int cargarUsuarios(const char *ruta, Usuario usuarios[], int max);
int guardarUsuario(const char *ruta, const Usuario *u);    // append si no existe
int existeUsuario(const Usuario usuarios[], int n, const char *username);

int login(const char *ruta, Usuario *out);
int registrarUsuario(const char *ruta, Rol rol, Usuario *out);

const char* nombreEspecialidad(Especialidad e);

#endif
