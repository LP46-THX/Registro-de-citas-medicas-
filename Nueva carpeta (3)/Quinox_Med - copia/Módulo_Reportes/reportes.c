
// reportes.c
#include <stdio.h>
#include "reportes.h"
#include "usuarios.h"

int generarReporteMedico(const char *rutaReportes, const Cita *c, const char *receta){
    if(!c || !receta) return 0;
    FILE *fcheck = fopen(rutaReportes, "r");
    int nuevo = (fcheck==NULL);
    if(fcheck) fclose(fcheck);

    FILE *f = fopen(rutaReportes, "a");
    if(!f) return 0;
    if(nuevo) fprintf(f, "cedulaPaciente;fecha;hora;codigoMedico;especialidad;receta\n");
    fprintf(f, "%s;%s;%s;%s;%d;%s\n",
            c->cedulaPaciente, c->fecha, c->hora, c->codigoMedico, (int)c->especialidad, receta);
    fclose(f);
    return 1;
}
