#include <stdio.h>
#include <string.h>
#include "gestion.h"

int mostrarMenu() {
    printf("\nSeleccione una opcion:\n");
    printf("1.Registrar Libro\n");
    printf("2.Mostrar Libros (Tabla)\n");
    printf("3.Buscar un Libro\n");
    printf("4.Actualizar Estado de Libro\n");
    printf("5.Borrar Libro\n");
    printf("6.Salir\n");
    printf(">> ");
    int seleccion = checarRangoEntero(1, 6);
    return seleccion;
}

void agregarItem(Item *inventario, int *totalReg) {
    if (*totalReg >= 10) {
        printf("Error: La biblioteca esta llena (Maximo 10 libros).\n");
        return;
    }

    int codigoDuplicado, idNuevo;
    printf("\n--- Registrar Libro %d ---\n", *totalReg + 1);
    
    do {
        codigoDuplicado = 0;
        printf("Ingrese el ID unico del libro: ");
        idNuevo = checarRangoEntero(1, 99999);
        
        for (int i = 0; i < *totalReg; i++) {
            if (inventario[i].codigo == idNuevo) {
                printf("Error: El ID ya pertenece a un libro registrado.\n");
                codigoDuplicado = 1;
                break;
            }
        }
    } while (codigoDuplicado == 1);

    inventario[*totalReg].codigo = idNuevo;

    printf("Ingrese el titulo del libro: ");
    capturarTexto(inventario[*totalReg].nombre, 100);

    printf("Ingrese el autor del libro: ");
    capturarTexto(inventario[*totalReg].creador, 50);

    printf("Ingrese el año de publicacion: ");
    inventario[*totalReg].periodo = checarRangoEntero(1, 2026);

    strcpy(inventario[*totalReg].situacion, "Disponible");

    printf("Libro registrado exitosamente.\n");
    (*totalReg)++;
}

void listarInventario(Item *inventario, int *totalReg) {
    if (*totalReg == 0) {
        printf("No hay libros registrados en el sistema.\n");
        return;
    }
    printf("\nID\t\tTitulo\t\t\tAutor\t\t\tAño\t\tEstado\n");
    for (int i = 0; i < *totalReg; i++) {
        printf("%d\t\t%-15s\t\t%-15s\t\t%d\t\t%s\n", 
               inventario[i].codigo, 
               inventario[i].nombre, 
               inventario[i].creador, 
               inventario[i].periodo, 
               inventario[i].situacion);
    }
}

void localizarItem(Item *inventario, int *totalReg) {
    if (*totalReg == 0) {
        printf("No hay libros registrados en el sistema.\n");
        return;
    }

    printf("¿Como desea buscar?\n1. Por ID\n2. Por Titulo\n>> ");
    int criterio = checarRangoEntero(1, 2);
    int indice = -1;

    if (criterio == 1) {
        printf("Ingrese el ID del libro que desea buscar: ");
        int codBuscar = checarRangoEntero(1, 99999);
        for (int i = 0; i < *totalReg; i++) {
            if (inventario[i].codigo == codBuscar) {
                indice = i;
                break;
            }
        }
    } else {
        char txtBuscar[100];
        printf("Ingrese el titulo exacto del libro que desea buscar: ");
        capturarTexto(txtBuscar, 100);
        for (int i = 0; i < *totalReg; i++) {
            if (strcmp(inventario[i].nombre, txtBuscar) == 0) {
                indice = i;
                break;
            }
        }
    }

    if (indice != -1) {
        printf("\n--- Informacion Completa del Libro ---\n");
        printf("ID: %d\n", inventario[indice].codigo);
        printf("Titulo: %s\n", inventario[indice].nombre);
        printf("Autor: %s\n", inventario[indice].creador);
        printf("Año: %d\n", inventario[indice].periodo);
        printf("Estado: %s\n", inventario[indice].situacion);
        printf("--------------------------------------\n");
    } else {
        printf("Error: Libro no encontrado.\n");
    }
}

void modificarSituacion(Item *inventario, int *totalReg) {
    if (*totalReg == 0) {
        printf("No hay libros registrados en el sistema.\n");
        return;
    }

    printf("Ingrese el ID del libro para cambiar su estado: ");
    int codBuscar = checarRangoEntero(1, 99999);
    int indice = -1;
    
    for (int i = 0; i < *totalReg; i++) {
        if (inventario[i].codigo == codBuscar) {
            indice = i;
            break;
        }
    }

    if (indice != -1) {
        printf("Libro: %s\n", inventario[indice].nombre);
        printf("El estado actual es: %s\n", inventario[indice].situacion);
        printf("Seleccione el nuevo estado:\n1. Disponible\n2. Prestado\n>> ");
        int seleccion = checarRangoEntero(1, 2);
        
        if (seleccion == 1) {
            strcpy(inventario[indice].situacion, "Disponible");
        } else {
            strcpy(inventario[indice].situacion, "Prestado");
        }
        printf("Estado actualizado con exito.\n");
    } else {
        printf("No se encontro el libro.\n");
    }
}

void removerItem(Item *inventario, int *totalReg) {
    if (*totalReg == 0) {
        printf("No hay libros para eliminar.\n");
        return;
    }
    printf("Ingrese el ID del libro que desea eliminar: ");
    int codBuscar = checarRangoEntero(1, 99999);
    int indice = -1;

    for (int i = 0; i < *totalReg; i++) {
        if (inventario[i].codigo == codBuscar) {
            indice = i;
            break;
        }
    }

    if (indice != -1) {
        for (int i = indice; i < (*totalReg) - 1; i++) {
            inventario[i] = inventario[i + 1];
        }
        (*totalReg)--;
        printf("Libro eliminado exitosamente.\n");
    } else {
        printf("No se encontro el libro para eliminar.\n");
    }
}

int checarRangoEntero(int min, int max) {
    int valor;
    int resultadoScan;
    do {
        resultadoScan = scanf("%d", &valor);
        while ((getchar()) != '\n');
        if (resultadoScan != 1 || valor < min || valor > max) {
            printf("Error: El valor ingresado es incorrecto\n");
            printf("Vuelva a ingresarlo: ");
        }
    } while (resultadoScan != 1 || valor < min || valor > max);
    return valor;
}

void capturarTexto(char *cadena, int longitud) {
    int tamano;
    fgets(cadena, longitud, stdin);
    tamano = strlen(cadena) - 1;
    if (cadena[tamano] == '\n') {
        cadena[tamano] = '\0';
    }
}