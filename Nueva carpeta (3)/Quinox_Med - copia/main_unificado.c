
#include <stdio.h>
#include <string.h>
#include "usuarios.h"
#include "citas.h"
#include "reportes.h"

int main(){
    Usuario current;
    int opcion=0;

    printf("1) Login\n2) Registrar Paciente\n3) Registrar Doctor\n4) Registrar Admin\nSeleccion: ");
    int sel; scanf("%d",&sel);
    if(sel==1){
        if(!login("keys.txt",&current)) return 0;
    }else if(sel>=2 && sel<=4){
        Rol r = (sel==2?ROL_PACIENTE:(sel==3?ROL_DOCTOR:ROL_ADMIN));
        if(!registrarUsuario("keys.txt", r, &current)) return 0;
        printf("Ahora inicie sesion...\n");
        if(!login("keys.txt",&current)) return 0;
    }else{
        printf("Opcion no valida.\n");
        return 0;
    }

    // Cargar citas desde archivo
    Cita citas[MAX_CITAS];
    int numCitas = cargarCitasDesdeArchivo("citasmed.txt", citas, MAX_CITAS);

    // Menus por rol
    if(current.rol==ROL_PACIENTE){
        do{
            printf("\n=== Paciente (%s) ===\n", current.cedula);
            printf("1) Ver citas activas\n2) Agendar cita\n3) Re-agendar cita\n4) Eliminar (inactivar) cita\n5) Salir\nOpcion: ");
            scanf("%d",&opcion);
            if(opcion==1){
                verCitasDisponibles(citas, numCitas);
            }else if(opcion==2){
                if(asignarCita(citas, &numCitas)){
                    // Guardar todo para asegurar persistencia
                    guardarTodasLasCitas("citasmed.txt", citas, numCitas);
                }
            }else if(opcion==3){
                char id[4], nf[11], nh[6];
                printf("ID cita: "); scanf("%3s", id);
                printf("Nueva fecha (DD/MM/AAAA): "); scanf("%10s", nf);
                printf("Nueva hora (HH:MM): "); scanf("%5s", nh);
                if(reagendarCita(citas, numCitas, id, current.cedula, nf, nh)){
                    guardarTodasLasCitas("citasmed.txt", citas, numCitas);
                }
            }else if(opcion==4){
                char id[4];
                printf("ID cita: "); scanf("%3s", id);
                if(eliminarCita(citas, numCitas, id, current.cedula)){
                    guardarTodasLasCitas("citasmed.txt", citas, numCitas);
                }
            }
        }while(opcion!=5);
    }
    else if(current.rol==ROL_DOCTOR){
        do{
            printf("\n=== Doctor (%s - %s) ===\n", current.codigoMedico, nombreEspecialidad(current.especialidad));
            printf("1) Ver citas activas\n2) Generar reporte medico\n3) Salir\nOpcion: ");
            scanf("%d",&opcion);
            if(opcion==1){
                verCitasDisponibles(citas, numCitas);
            }else if(opcion==2){
                // el doctor genera reporte sobre una cita activa
                char id[4]; printf("ID cita: "); scanf("%3s", id);
                int idx=-1; for(int i=0;i<numCitas;i++){
                    if(strcmp(citas[i].idCita,id)==0 && citas[i].estado==CITA_ACTIVA){
                        idx=i; break;
                    }
                }
                if(idx==-1){ printf("Cita no encontrada.\n"); }
                else{
                    // aseguramos especialidad del doctor (snapshot)
                    citas[idx].especialidad = current.especialidad;
                    char receta[128];
                    printf("Receta: ");
                    getchar(); // limpiar \n
                    fgets(receta,sizeof(receta),stdin);
                    // quitar \n
                    size_t n=strlen(receta); if(n && receta[n-1]=='\n') receta[n-1]='\0';
                    if(generarReporteMedico("rectmed.txt", &citas[idx], receta)){
                        printf("Reporte generado.\n");
                    }
                }
            }
        }while(opcion!=3);
    }
    else if(current.rol==ROL_ADMIN){
        do{
            printf("\n=== Admin ===\n");
            printf("1) Listar todas las citas\n2) Ver citas activas\n3) Salir\nOpcion: ");
            scanf("%d",&opcion);
            if(opcion==1) listarCitas(citas, numCitas);
            else if(opcion==2) verCitasDisponibles(citas, numCitas);
        }while(opcion!=3);
    }

    // Persistir estado al salir
    guardarTodasLasCitas("citasmed.txt", citas, numCitas);
    return 0;
}
