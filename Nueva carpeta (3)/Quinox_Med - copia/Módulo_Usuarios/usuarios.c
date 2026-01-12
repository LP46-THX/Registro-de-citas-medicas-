
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "usuarios.h"

static void trim_nl(char *s){
    size_t n=strlen(s);
    if(n && s[n-1]=='\n') s[n-1]='\0';
}

const char* nombreEspecialidad(Especialidad e){
    switch(e){
        case ESP_OFTALMOLOGIA:  return "Oftalmologia";
        case ESP_CARDIOLOGIA:   return "Cardiologia";
        case ESP_ANESTESIOLOGIA:return "Anestesiologia";
        case ESP_GENETICA:      return "Genetica";
        default:                return "Ninguna";
    }
}

int cargarUsuarios(const char *ruta, Usuario usuarios[], int max){
    FILE *f = fopen(ruta, "r");
    if(!f) return 0;
    char linea[256];
    int count=0;
    // saltar cabecera si existe
    fgets(linea, sizeof(linea), f);
    while(fgets(linea, sizeof(linea), f) && count<max){
        trim_nl(linea);
        if(!strlen(linea)) continue;
        Usuario u; memset(&u,0,sizeof(u));
        // ROL;username;password;cedula;codigoMedico;especialidad
        char *tok = strtok(linea, ";");
        if(!tok) continue;
        u.rol = (Rol)atoi(tok);

        tok = strtok(NULL, ";"); if(!tok) continue; strncpy(u.username,tok,sizeof(u.username)-1);
        tok = strtok(NULL, ";"); if(!tok) continue; strncpy(u.password,tok,sizeof(u.password)-1);
        tok = strtok(NULL, ";"); if(!tok) tok="";   strncpy(u.cedula,tok,sizeof(u.cedula)-1);
        tok = strtok(NULL, ";"); if(!tok) tok="";   strncpy(u.codigoMedico,tok,sizeof(u.codigoMedico)-1);
        tok = strtok(NULL, ";"); u.especialidad = tok? (Especialidad)atoi(tok):ESP_NINGUNA;

        usuarios[count++] = u;
    }
    fclose(f);
    return count;
}

int existeUsuario(const Usuario usuarios[], int n, const char *username){
    for(int i=0;i<n;i++){
        if(strcmp(usuarios[i].username, username)==0) return 1;
    }
    return 0;
}

int guardarUsuario(const char *ruta, const Usuario *u){
    // si el archivo no existe, escribir cabecera
    FILE *fcheck = fopen(ruta, "r");
    int nuevo = (fcheck==NULL);
    if(fcheck) fclose(fcheck);

    FILE *f = fopen(ruta, "a");
    if(!f) return 0;
    if(nuevo) fprintf(f, "ROL;username;password;cedula;codigoMedico;especialidad\n");
    fprintf(f, "%d;%s;%s;%s;%s;%d\n",
            (int)u->rol, u->username, u->password, u->cedula, u->codigoMedico, (int)u->especialidad);
    fclose(f);
    return 1;
}

int login(const char *ruta, Usuario *out){
    Usuario usuarios[500];
    int n = cargarUsuarios(ruta, usuarios, 500);
    char user[32], pass[32];
    printf("Usuario: "); scanf("%31s", user);
    printf("Contrasena: "); scanf("%31s", pass);

    for(int i=0;i<n;i++){
        if(strcmp(usuarios[i].username,user)==0 && strcmp(usuarios[i].password,pass)==0){
            *out = usuarios[i];
            return 1;
        }
    }
    printf("Usuario no encontrado o contrasena incorrecta.\n");
    return 0;
}

int registrarUsuario(const char *ruta, Rol rol, Usuario *out){
    Usuario usuarios[500];
    int n = cargarUsuarios(ruta, usuarios, 500);

    Usuario u; memset(&u,0,sizeof(u));
    u.rol = rol;

    printf("Crear usuario\n");
    printf("Username: "); scanf("%31s", u.username);
    if(existeUsuario(usuarios,n,u.username)){
        printf("Error: ya existe ese username.\n");
        return 0;
    }
    printf("Contrasena: "); scanf("%31s", u.password);

    if(rol==ROL_PACIENTE){
        printf("Cedula: "); scanf("%15s", u.cedula);
        u.especialidad = ESP_NINGUNA;
    }else if(rol==ROL_DOCTOR){
        printf("Codigo medico (ej. MD001): "); scanf("%9s", u.codigoMedico);
        printf("Especialidad [1-Oftalmo,2-Cardio,3-Anestesio,4-Genetica]: ");
        int e; scanf("%d", &e);
        if(e<1 || e>4) e=ESP_NINGUNA;
        u.especialidad = (Especialidad)e;
    }else{
        u.especialidad = ESP_NINGUNA;
    }

    if(!guardarUsuario(ruta, &u)) return 0;
    *out = u;
    printf("Usuario creado correctamente.\n");
    return 1;
}
