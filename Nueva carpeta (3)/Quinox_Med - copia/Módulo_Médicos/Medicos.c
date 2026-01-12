#include "medicos.h"

void limpiarBuffer(void) {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

int validarEspecialidad(const char *especialidad) {
	return (strlen(especialidad) > 0 && especialidad[0] != ' ');
}

int esCodigoUnico(const char *codigo, Medico medicos[], int numMedicos) {
	for (int i = 0; i < numMedicos; i++) {
		if (strcmp(medicos[i].codigo, codigo) == 0) {
			return 0;
		}
	}
	return 1;
}

void listarMedicos(Medico medicos[], int numMedicos) {
	if (numMedicos == 0) {
		printf("No hay medicos registrados.\n");
		return;
	}
	
	printf("\n=== LISTA DE MEDICOS ===\n");
	printf("%-8s %-25s %-20s %-15s\n", "CODIGO", "NOMBRE", "ESPECIALIDAD", "HORARIO");
	printf("------------------------------------------------\n");
	
	for (int i = 0; i < numMedicos; i++) {
		printf("%-8s %-25s %-20s %-15s\n",
			   medicos[i].codigo, medicos[i].nombre,
			   medicos[i].especialidad, medicos[i].horario);
	}
	printf("------------------------ Total: %d medicos\n", numMedicos);
}

int registrarMedico(Medico medicos[], int *numMedicos) {
	if (*numMedicos >= MAX_MEDICOS) {
		printf("Error: Capacidad maxima de medicos alcanzada (%d).\n", MAX_MEDICOS);
		return 0;
	}
	
	Medico nuevoMedico;
	char codigoInput[10];
	int valido = 0;
	
	do {
		printf("Ingrese codigo del medico (max 9 caracteres): ");
		scanf("%9s", codigoInput);
		limpiarBuffer();
		
		if (strlen(codigoInput) < 1 || strlen(codigoInput) > 9) {
			printf("Error: Codigo debe tener entre 1 y 9 caracteres.\n");
			continue;
		}
		
		if (!esCodigoUnico(codigoInput, medicos, *numMedicos)) {
			printf("Error: El codigo '%s' ya existe. Ingrese otro.\n", codigoInput);
			continue;
		}
		valido = 1;
	} while (!valido);
	
	strcpy(nuevoMedico.codigo, codigoInput);
	
	do {
		printf("Ingrese nombre del medico: ");
		fgets(nuevoMedico.nombre, sizeof(nuevoMedico.nombre), stdin);
		nuevoMedico.nombre[strcspn(nuevoMedico.nombre, "\n")] = 0;
		
		if (strlen(nuevoMedico.nombre) < 2) {
			printf("Error: Nombre debe tener al menos 2 caracteres.\n");
		}
	} while (strlen(nuevoMedico.nombre) < 2);
	
	do {
		printf("Ingrese especialidad: ");
		fgets(nuevoMedico.especialidad, sizeof(nuevoMedico.especialidad), stdin);
		nuevoMedico.especialidad[strcspn(nuevoMedico.especialidad, "\n")] = 0;
		
		if (!validarEspecialidad(nuevoMedico.especialidad)) {
			printf("Error: La especialidad no puede estar vacia.\n");
		}
	} while (!validarEspecialidad(nuevoMedico.especialidad));
	
	printf("Ingrese horario disponible: ");
	fgets(nuevoMedico.horario, sizeof(nuevoMedico.horario), stdin);
	nuevoMedico.horario[strcspn(nuevoMedico.horario, "\n")] = 0;
	
	medicos[*numMedicos] = nuevoMedico;
	(*numMedicos)++;
	
	printf("Medico registrado exitosamente!\n");
	return 1;
}
