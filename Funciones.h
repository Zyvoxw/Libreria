typedef struct {
    int ID;
    char Titulo[100];
    char Autor[50];
    int AñoPublicacion;

    int CantidadTotal;
    int Disponibles;
    int Prestados;

    char Estado[20];
} libro;

// validaciones
void leerCadena(char *cadena, int n);
float floatPositivo();
int intPositivo();
int soloLetras(char cadena[]);

// menu
int menu();

//libros
int soloLetras(char cadena[]);
void eliminarLibro(libro libros[], int *total);
void agregarLibro(libro *libro, int *total);
void listarLibros(libro *libro, int total);
int buscarLibroID(libro *libro, int total, int idBuscado);
int buscarLibroTitulo(libro *libro, int total, char tituloBuscado[]);
void buscarLibro(libro libro[], int total);
void actualizarEstadoLibro(libro libro[], int total);
