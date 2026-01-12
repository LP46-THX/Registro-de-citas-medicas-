#ifndef PACIENTES_H
#define PACIENTES_H

#define MAX_NOMBRE   50
#define MAX_CEDULA   20
#define MAX_TELEFONO 15
#define MAX_CORREO   50
#define MAX_PACIENTES 100

typedef struct {
	char nombre[MAX_NOMBRE];
	char cedula[MAX_CEDULA];
	int  edad;
	char telefono[MAX_TELEFONO];
	char correo[MAX_CORREO];
} Paciente;

typedef struct {
	Paciente pacientes[MAX_PACIENTES];
	int cantidad;
} ListaPacientes;

/* Funciones de la librería */
void crearListaPacientes(ListaPacientes *lista);
int  agregarPaciente(ListaPacientes *lista,
					 const char *nombre,
					 const char *cedula,
					 int edad,
					 const char *telefono,
					 const char *correo);
void mostrarPaciente(const Paciente *p);
void mostrarListaPacientes(const ListaPacientes *lista);

#endif
