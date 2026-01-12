#include "pacientes.h"
#include <stdio.h>
#include <string.h>

void crearListaPacientes(ListaPacientes *lista) {
	lista->cantidad = 0;
}

int agregarPaciente(ListaPacientes *lista,
					const char *nombre,
					const char *cedula,
					int edad,
					const char *telefono,
					const char *correo) {
	
	if (lista->cantidad >= MAX_PACIENTES) {
		printf("Lista llena. No se puede agregar mas.\n");
		return 0;
	}
	
	for (int i = 0; i < lista->cantidad; i++) {
		if (strcmp(lista->pacientes[i].cedula, cedula) == 0) {
			printf("Ya existe un paciente con esa cedula.\n");
			return 0;
		}
	}
	
	if (edad < 0 || edad > 120) {
		printf("Edad invalida.\n");
		return 0;
	}
	
	Paciente *p = &lista->pacientes[lista->cantidad];
	
	strncpy(p->nombre,   nombre,   MAX_NOMBRE-1);
	p->nombre[MAX_NOMBRE-1] = '\0';
	
	strncpy(p->cedula,   cedula,   MAX_CEDULA-1);
	p->cedula[MAX_CEDULA-1] = '\0';
	
	p->edad = edad;
	
	strncpy(p->telefono, telefono, MAX_TELEFONO-1);
	p->telefono[MAX_TELEFONO-1] = '\0';
	
	strncpy(p->correo,   correo,   MAX_CORREO-1);
	p->correo[MAX_CORREO-1] = '\0';
	
	lista->cantidad++;
	return 1;
}
					
					void mostrarPaciente(const Paciente *p) {
						printf("Nombre:   %s\n", p->nombre);
						printf("Cedula:   %s\n", p->cedula);
						printf("Edad:     %d\n", p->edad);
						printf("Telefono: %s\n", p->telefono);
						printf("Correo:   %s\n", p->correo);
						printf("--------------------------\n");
					}
					
					void mostrarListaPacientes(const ListaPacientes *lista) {
						if (lista->cantidad == 0) {
							printf("No hay pacientes cargados.\n");
							return;
						}
						
						printf("\n=== LISTA DE PACIENTES (%d) ===\n\n", lista->cantidad);
						for (int i = 0; i < lista->cantidad; i++) {
							mostrarPaciente(&lista->pacientes[i]);
						}
					}
					
