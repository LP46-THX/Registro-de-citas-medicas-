
#ifndef CITAS_H
#define CITAS_H

#include "usuarios.h"

#define MAX_CITAS 500

typedef enum { CITA_INACTIVA=0, CITA_ACTIVA=1 } EstadoCita;

typedef struct {
    char idCita[4];         // "001"
    char cedulaPaciente[15];
    char codigoMedico[10];
    char fecha[11];         // DD/MM/AAAA
    char hora[6];           // HH:MM
    EstadoCita estado;      // A/I
    Especialidad especialidad; // snapshot del doctor para reportes
} Cita;

// EXISTENTES (tu archivo ya tiene estas firmas):
int esHorarioDisponible(Cita citas[], int numCitas, const char *codigoMedico, const char *fecha, const char *hora);
int asignarCita(Cita citas[], int *numCitas);      // se mantiene por compatibilidad
void listarCitas(Cita citas[], int numCitas);      // se mantiene

// NUEVAS
void verCitasDisponibles(Cita citas[], int numCitas);
int reagendarCita(Cita citas[], int numCitas, const char *idCita, const char *cedulaPaciente, const char *nuevaFecha, const char *nuevaHora);
int eliminarCita(Cita citas[], int numCitas, const char *idCita, const char *cedulaPaciente); // inactivar

// Persistencia
int cargarCitasDesdeArchivo(const char *ruta, Cita citas[], int max);
int guardarTodasLasCitas(const char *ruta, Cita citas[], int numCitas);
int guardarCitaAppend(const char *ruta, const Cita *c);

#endif
