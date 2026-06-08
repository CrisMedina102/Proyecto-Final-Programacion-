#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#define ARCHIVO_DATOS "biblioteca.dat"
#define MAX_TITULO 80
#define MAX_AUTOR 60
#define MAX_GENERO 40
#define MAX_ITEMS 10000

typedef enum {
    TIPO_LIBRO = 1,
    TIPO_REVISTA = 2,
    TIPO_VIDEOJUEGO = 3
} TipoItem;

typedef enum {
    DISPONIBLE = 1,
    PRESTADO = 2
} Estado;

typedef struct {
    int id;
    char titulo[MAX_TITULO];
    char autor[MAX_AUTOR];
    int anio;
    char genero[MAX_GENERO];
    TipoItem tipo;
    Estado estado;
} Item;

typedef struct {
    Item *items;
    int cantidad;
    int siguienteId;
} Coleccion;

typedef struct {
    int total;
    int disponibles;
    int prestados;
    int libros;
    int revistas;
    int videojuegos;
} Reporte;

void inicializarColeccion(Coleccion *coleccion);
int cargarArchivo(Coleccion *coleccion);
int guardarArchivo(const Coleccion *coleccion);
void liberarColeccion(Coleccion *coleccion);

int agregarItem(Coleccion *coleccion, Item nuevo);
int modificarItem(Coleccion *coleccion, int indice, Item nuevo);
int eliminarItem(Coleccion *coleccion, int indice);

int buscarIndicePorId(const Coleccion *coleccion, int id);
int buscarIndicePorTitulo(const Coleccion *coleccion, const char *texto, int inicio);
int contieneTexto(const char *texto, const char *busqueda);

Reporte generarReporte(const Coleccion *coleccion);
const char *estadoTexto(Estado estado);
const char *tipoTexto(TipoItem tipo);

#endif
