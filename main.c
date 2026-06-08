#include <stdio.h>
#include <windows.h> 
#include "gestion.h"

int main (int argc, char *argv[]) {
    SetConsoleOutputCP(65001); 
    SetConsoleCP(65001);

    Item inventario[10];
    int totalReg = 0, opcionMenu = 0, reintentar = 0;

    do {
        opcionMenu = mostrarMenu();

        switch (opcionMenu) {
            case 1:
                agregarItem(inventario, &totalReg);
                break;
            case 2:
                listarInventario(inventario, &totalReg);
                break;
            case 3:
                localizarItem(inventario, &totalReg); 
                break;
            case 4:
                modificarSituacion(inventario, &totalReg);
                break;
            case 5:
                removerItem(inventario, &totalReg);
                break;
            case 6:
                printf("Saliendo del sistema...\n");
                return 0;
            default:
                printf("Opcion no valida.\n");
                break;
        }
        printf("Desea seleccionar otra opcion 1.Si/2.No: ");
        reintentar = checarRangoEntero(1, 2);
    } while (reintentar == 1);

    return 0;
}