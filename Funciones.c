#include <stdio.h>
#include <string.h>
#include "funciones.h"

void leerCadena(char *cadena, int n){
    fflush(stdin);
    fgets(cadena,n,stdin);
    int len = strlen(cadena)-1;
    cadena[len]='\0';
}

float floatPositivo(){
    float num;
    int aux;
    do{
        fflush(stdin);
        aux = scanf("%f",&num);
        if(aux!=1 || num<0){
            printf("El dato ingresado es incorrecto\n");
            printf("Vuelva a ingresarlo: \n");
        }
    }while(aux!=1 || num<0);
    return num;
}

int intPositivo(){
    int num;
    int aux;
    do{
        fflush(stdin);
        aux = scanf("%d",&num);
        if(aux!=1 || num<0){
            printf("El dato ingresado es incorrecto\n");
            printf("Vuelva a ingresarlo: \n");
        }
    }while(aux!=1 || num<0);
    return num;
}

int menu(){
    int opc;
    printf("--------MENU---------\n");
    printf("1. Registrar libro\n");
    printf("2. Listar libros\n");
    printf("3. Buscar libro\n");
    printf("4. Actualizar estado del libro\n");
    printf("5. Eliminar libro\n");
    printf("6. Salir\n");
    printf(">>");
    printf("Seleccione una opcion: ");
    scanf("%d",&opc);
    return opc;
}

void agregarLibro(libro *libro, int *total){
    int continuar=1;
    do{
        if(*total >= 10){
            printf("La biblioteca esta llena.\n");
            return;
        }
        int repetido, idNuevo;
        do{ 
            
            repetido = 0;
            printf("\nIngrese ID del libro: ");
            idNuevo = intPositivo();

            for (int i = 0; i < *total; i++) {
                if (libro[i].ID == idNuevo) {
                    repetido = 1;
                    printf("ID repetido. Ingrese un ID diferente\n");
                    break;
                }
            }
        } while (repetido ==1);    
        libro[*total].ID = idNuevo;

        printf("Ingrese Titulo del libro: \n");
        fflush(stdin);
        leerCadena(libro[*total].Titulo, 100);

        do {
            printf("Ingrese Autor del libro: \n");
            fflush(stdin);
            leerCadena(libro[*total].Autor, 50);

            if (!soloLetras(libro[*total].Autor)) {
                printf("Solo letras\n");
            }
        } while (!soloLetras(libro[*total].Autor));

        do {
            printf("Ingrese Año de Publicacion:\n ");
            libro[*total].AñoPublicacion = intPositivo();

            if (libro[*total].AñoPublicacion < 1000 || libro[*total].AñoPublicacion > 2025) {
                printf("Error. Ingrese un año valido\n");
            }
        } while (libro[*total].AñoPublicacion < 1000 || libro[*total].AñoPublicacion > 2025);

        printf("Ingrese la cantidad total de libros: \n");
        libro[*total].CantidadTotal = intPositivo();

        do {
            printf("Cuantos libros estan disponibles?: \n");
            libro[*total].Disponibles = intPositivo();

            if (libro[*total].Disponibles > libro[*total].CantidadTotal) {
                printf("Error\n");
            }
        } while (libro[*total].Disponibles > libro[*total].CantidadTotal);

        libro[*total].Prestados = libro[*total].CantidadTotal - libro[*total].Disponibles;

        if (libro[*total].Prestados > 0)
            strcpy(libro[*total].Estado, "Prestado");
        else
            strcpy(libro[*total].Estado, "Disponible");

        (*total)++;
        printf("Libro agregado correctamente.\n");
        printf("Desea añadir otro libro (1.Si / 2.No): \n");
        continuar = intPositivo();
    }while (continuar==1);
}


void listarLibros(libro *libro, int total){
    if(total == 0){
        printf("No hay libros registrados.\n");
        return;
    }

    printf("\n# | ID \t | Titulo\t | Autor\t | Año | Total | Disponible | Prestado\n");

    for(int i = 0; i < total; i++){
        printf("%d | %d | %s | %s  | %d | %d | %d | %d\n",
            i,
            libro[i].ID,
            libro[i].Titulo,
            libro[i].Autor,
            libro[i].AñoPublicacion,
            libro[i].CantidadTotal,
            libro[i].Disponibles,
            libro[i].Prestados);
    }
}

int buscarLibroID(libro *libro, int total, int idBuscado){
    for(int i = 0; i < total; i++){
        if(libro[i].ID == idBuscado){
            return i;
        }
    }
    return -1;
}

int buscarLibroTitulo(libro *libro, int total, char tituloBuscado[]){
    for(int i = 0; i < total; i++){
        if(strcmp(libro[i].Titulo, tituloBuscado) == 0){
            return i;
        }
    }
    return -1;
}

void buscarLibro(libro libro[], int total){
    int opcion, id, pos=-1;
    char titulo[100];

    if (total == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    printf("\nBuscar por:\n1. ID\n2. Titulo\n");
    opcion = intPositivo();

    if(opcion == 1){
        printf("Ingrese ID: ");
        id = intPositivo();
        pos = buscarLibroID(libro, total, id);

    } else if(opcion == 2){
        printf("Ingrese el Titulo: ");
        leerCadena(titulo, 100);
        pos = buscarLibroTitulo(libro, total, titulo);
    }

    if (pos == -1){
        printf("Libro no encontrado.\n");
        return;
    }

    printf("\nLibro encontrado:\n");
    printf("ID: %d | Titulo: %s | Autor: %s | Año: %d | Total %d | Estado Disponible: %d | Estado Prestado: %d\n",
           libro[pos].ID,
           libro[pos].Titulo,
           libro[pos].Autor,
           libro[pos].AñoPublicacion,
           libro[pos].CantidadTotal,
           libro[pos].Disponibles,
           libro[pos].Prestados);
}

void actualizarEstadoLibro(libro libro[], int total){
    int opcion, id, pos = -1;
    char titulo[100];

    if (total == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    printf("\nActualizar estado:\n1. Buscar por ID\n2. Buscar por Titulo\n");
    opcion = intPositivo();

    if (opcion == 1) {
        printf("Ingrese ID: ");
        id = intPositivo();
        pos = buscarLibroID(libro, total, id);

    } else if (opcion == 2) {
        printf("Ingrese Titulo: ");
        leerCadena(titulo, 100);
        pos = buscarLibroTitulo(libro, total, titulo);
    }else {
        printf("Opcion invalida.\n");
        return;
    }

    if (pos == -1) {
        printf("Libro no encontrado.\n");
        return;
    }
    printf("\nLibro encontrado:\n");
    printf("Titulo: %s\n", libro[pos].Titulo);
    printf("Total: %d | Disponibles: %d | Prestados: %d\n",
           libro[pos].CantidadTotal,
           libro[pos].Disponibles,
           libro[pos].Prestados);

    printf("\nEscoja una opcion: \n");
    printf("1. Prestar libro\n");
    printf("2. Devolver libro\n");
    printf("Opcion: ");
    int accion = intPositivo();

    if (accion == 1) {
        if (libro[pos].Disponibles > 0) {
            libro[pos].Disponibles--;
            libro[pos].Prestados++;
            printf("Libro prestado correctamente.\n");
        } else {
            printf("No hay libros disponibles para prestar.\n");
        }

    } else if (accion == 2) {
        if (libro[pos].Prestados > 0) {
            libro[pos].Disponibles++;
            libro[pos].Prestados--;
            printf("Libro devuelto correctamente.\n");
        } else {
            printf("No hay libros prestados para devolver.\n");
        }

    } else {
        printf("Opcion invalida.\n");
        return;
    }

    printf("Estado actualizado: Disponibles: %d | Prestados: %d\n",
           libro[pos].Disponibles,
           libro[pos].Prestados);
}

int soloLetras(char cadena[]) {
    for (int i = 0; cadena[i] != '\0'; i++) {
        if (!((cadena[i] >= 'A' && cadena[i] <= 'Z') ||
              (cadena[i] >= 'a' && cadena[i] <= 'z') ||
              cadena[i] == ' ')) {
            return 0;
        }
    }
    return 1;
}

void eliminarLibro(libro libro[], int *total){
    int pos;

    if (*total == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    listarLibros(libro, *total);

    printf("\nIngrese el numero del libro a eliminar: ");
    pos = intPositivo();

    if (pos < 0 || pos >= *total) {
        printf("opcion invalida \n");
        return;
    }

    for (int i = pos; i < (*total - 1); i++) {
        libro[i] = libro[i + 1];
    }

    (*total)--;

    printf("Libro eliminado correctamente.\n");
}


