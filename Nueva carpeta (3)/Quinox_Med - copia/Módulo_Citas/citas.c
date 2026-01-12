
#include <stdio.h>
#include <string.h>
#include "citas.h"

// ====== TUS FUNCIONES ORIGINALES (ligeramente adaptadas) ======

int esHorarioDisponible(Cita citas[], int numCitas,
                        const char *codigoMedico,
                        const char *fecha,
                        const char *hora) {
    for (int i = 0; i < numCitas; i++) {
        if (strcmp(citas[i].codigoMedico, codigoMedico) == 0 &&
            strcmp(citas[i].fecha, fecha) == 0 &&
            strcmp(citas[i].hora, hora) == 0 &&
            citas[i].estado == CITA_ACTIVA) {
            return 0; // ya hay una cita activa en ese horario para ese médico
        }
    }
    return 1;
}

int asignarCita(Cita citas[], int *numCitas) {
    if (*numCitas >= MAX_CITAS) {
        printf("Error: Capacidad maxima de citas alcanzada.\n");
        return 0;
    }
    Cita nueva;
    printf("Cedula del paciente: ");
    scanf("%14s", nueva.cedulaPaciente);
    printf("Codigo del medico: ");
    scanf("%9s", nueva.codigoMedico);
    printf("Fecha (DD/MM/AAAA): ");
    scanf("%10s", nueva.fecha);
    printf("Hora (HH:MM): ");
    scanf("%5s", nueva.hora);

    if (!esHorarioDisponible(citas, *numCitas, nueva.codigoMedico, nueva.fecha, nueva.hora)) {
        printf("Error: El medico ya tiene una cita en esa fecha y hora.\n");
        return 0;
    }

    sprintf(nueva.idCita, "%03d", *numCitas + 1);
    nueva.estado = CITA_ACTIVA;
    nueva.especialidad = ESP_NINGUNA; // si tienes el doctor, aquí puedes setear su especialidad

    citas[*numCitas] = nueva;
    (*numCitas)++;

    printf("Cita asignada correctamente.\n");
    return 1;
}

void listarCitas(Cita citas[], int numCitas) {
    if (numCitas == 0) {
        printf("No hay citas registradas.\n");
        return;
    }
    printf("\n=== LISTA DE CITAS ===\n");
    printf("%-6s %-15s %-10s %-11s %-6s %-7s %-14s\n",
           "ID", "CEDULA", "MEDICO", "FECHA", "HORA", "ESTADO", "ESPECIALIDAD");
    for (int i = 0; i < numCitas; i++) {
        printf("%-6s %-15s %-10s %-11s %-6s %-7s %-14s\n",
               citas[i].idCita,
               citas[i].cedulaPaciente,
               citas[i].codigoMedico,
               citas[i].fecha,
               citas[i].hora,
               (citas[i].estado==CITA_ACTIVA?"A":"I"),
               nombreEspecialidad(citas[i].especialidad));
    }
}

// ====== NUEVAS FUNCIONES ======

void verCitasDisponibles(Cita citas[], int numCitas){
    int hay=0;
    printf("\n=== CITAS ACTIVAS ===\n");
    printf("%-6s %-15s %-10s %-11s %-6s %-14s\n",
           "ID", "CEDULA", "MEDICO", "FECHA", "HORA", "ESPECIALIDAD");
    for(int i=0;i<numCitas;i++){
        if(citas[i].estado==CITA_ACTIVA){
            hay=1;
            printf("%-6s %-15s %-10s %-11s %-6s %-14s\n",
                   citas[i].idCita, citas[i].cedulaPaciente, citas[i].codigoMedico,
                   citas[i].fecha, citas[i].hora, nombreEspecialidad(citas[i].especialidad));
        }
    }
    if(!hay) printf("No hay citas activas.\n");
}

int reagendarCita(Cita citas[], int numCitas,
                  const char *idCita, const char *cedulaPaciente,
                  const char *nuevaFecha, const char *nuevaHora){
    for(int i=0;i<numCitas;i++){
        if(strcmp(citas[i].idCita,idCita)==0 &&
           strcmp(citas[i].cedulaPaciente,cedulaPaciente)==0 &&
           citas[i].estado==CITA_ACTIVA){
            // validar disponibilidad para el mismo medico
            if(!esHorarioDisponible(citas, numCitas, citas[i].codigoMedico, nuevaFecha, nuevaHora)){
                printf("Ese horario no esta disponible.\n");
                return 0;
            }
            strncpy(citas[i].fecha, nuevaFecha, sizeof(citas[i].fecha)-1);
            strncpy(citas[i].hora,  nuevaHora,  sizeof(citas[i].hora)-1);
            printf("Cita %s re-agendada.\n", citas[i].idCita);
            return 1;
        }
    }
    printf("No se encontro la cita activa para ese paciente.\n");
    return 0;
}

int eliminarCita(Cita citas[], int numCitas,
                 const char *idCita, const char *cedulaPaciente){
    for(int i=0;i<numCitas;i++){
        if(strcmp(citas[i].idCita,idCita)==0 &&
           strcmp(citas[i].cedulaPaciente,cedulaPaciente)==0 &&
           citas[i].estado==CITA_ACTIVA){
            citas[i].estado = CITA_INACTIVA;
            printf("Cita %s marcada como inactiva.\n", citas[i].idCita);
            return 1;
        }
    }
    printf("No se encontro la cita activa para ese paciente.\n");
    return 0;
}

// ====== PERSISTENCIA ======

int cargarCitasDesdeArchivo(const char *ruta, Cita citas[], int max){
    FILE *f = fopen(ruta, "r");
    if(!f) return 0;
    char linea[256]; int count=0;
    fgets(linea,sizeof(linea),f); // cabecera
    while(fgets(linea,sizeof(linea),f) && count<max){
        // id;cedulaPaciente;codigoMedico;fecha;hora;estado;especialidad
        char *tok = strtok(linea,";");
        if(!tok) continue;
        Cita c; memset(&c,0,sizeof(c));
        strncpy(c.idCita, tok, sizeof(c.idCita)-1);

        tok = strtok(NULL,";"); if(tok) strncpy(c.cedulaPaciente,tok,sizeof(c.cedulaPaciente)-1);
        tok = strtok(NULL,";"); if(tok) strncpy(c.codigoMedico,tok,sizeof(c.codigoMedico)-1);
        tok = strtok(NULL,";"); if(tok) strncpy(c.fecha,tok,sizeof(c.fecha)-1);
        tok = strtok(NULL,";"); if(tok) strncpy(c.hora,tok,sizeof(c.hora)-1);
        tok = strtok(NULL,";"); c.estado = (tok && tok[0]=='A')?CITA_ACTIVA:CITA_INACTIVA;
        tok = strtok(NULL,";\n"); c.especialidad = (tok)? (Especialidad)atoi(tok):ESP_NINGUNA;

        citas[count++] = c;
    }
    fclose(f);
    return count;
}

int guardarTodasLasCitas(const char *ruta, Cita citas[], int numCitas){
    FILE *f = fopen(ruta, "w");
    if(!f) return 0;
    fprintf(f, "id;cedulaPaciente;codigoMedico;fecha;hora;estado;especialidad\n");
    for(int i=0;i<numCitas;i++){
        fprintf(f, "%s;%s;%s;%s;%s;%c;%d\n",
            citas[i].idCita, citas[i].cedulaPaciente, citas[i].codigoMedico,
            citas[i].fecha, citas[i].hora,
            (citas[i].estado==CITA_ACTIVA?'A':'I'),
            (int)citas[i].especialidad);
    }
    fclose(f);
    return 1;
}

int guardarCitaAppend(const char *ruta, const Cita *c){
    FILE *fcheck = fopen(ruta, "r");
    int nuevo = (fcheck==NULL);
    if(fcheck) fclose(fcheck);

    FILE *f = fopen(ruta, "a");
    if(!f) return 0;
    if(nuevo) fprintf(f, "id;cedulaPaciente;codigoMedico;fecha;hora;estado;especialidad\n");
    fprintf(f, "%s;%s;%s;%s;%s;%c;%d\n",
            c->idCita, c->cedulaPaciente, c->codigoMedico,
            c->fecha, c->hora, (c->estado==CITA_ACTIVA?'A':'I'), (int)c->especialidad);
    fclose(f);
    return 1;
}
