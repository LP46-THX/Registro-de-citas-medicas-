#ifndef MEDICOS_H
#define MEDICOS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	char codigo[10];
	char nombre[50];
	char especialidad[30];
	char horario[20];
} Medico;

#define MAX_MEDICOS 100

int registrarMedico(Medico medicos[], int *numMedicos);
int esCodigoUnico(const char *codigo, Medico medicos[], int numMedicos);
void listarMedicos(Medico medicos[], int numMedicos);
int validarEspecialidad(const char *especialidad);
void limpiarBuffer(void);

#endif
