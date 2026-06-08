#ifndef GESTION_H
#define GESTION_H

typedef struct {
    int codigo;
    char nombre[100];
    char creador[50];
    int periodo;
    char situacion[15]; 
} Item;

int mostrarMenu();
void capturarTexto(char *cadena, int longitud);
int checarRangoEntero(int min, int max);

void agregarItem(Item *inventario, int *totalReg);
void listarInventario(Item *inventario, int *totalReg);
void localizarItem(Item *inventario, int *totalReg);
void modificarSituacion(Item *inventario, int *totalReg);
void removerItem(Item *inventario, int *totalReg);

#endif