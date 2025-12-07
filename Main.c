#include <stdio.h>
#include "funciones.h"

int main() {

    libro libros[10];
    int total = 0;
    int opc;

    do {
        opc = menu();

        switch (opc) {

        case 1:
            agregarLibro(libros, &total);
            break;

        case 2:
            listarLibros(libros, total);
            break;

        case 3:
            buscarLibro(libros, total);
            break;

        case 4:
            actualizarEstadoLibro(libros, total);
            break;

        case 5:
            eliminarLibro(libros, &total);
            break;

        case 6:
            printf("Saliendo del programa...\n");
            break;

        default:
            printf("Opcion invalida, intente de nuevo.\n");
        }

    } while (opc != 6);

    return 0;
}
