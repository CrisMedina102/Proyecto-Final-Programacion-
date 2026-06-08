#include "biblioteca.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void inicializarColeccion(Coleccion *coleccion) {
    coleccion->items = (Item *)calloc(1, sizeof(Item));
    coleccion->cantidad = 0;
    coleccion->siguienteId = 1;

    if (coleccion->items == NULL) {
        printf("Error: no se pudo asignar memoria inicial.\n");
        exit(1);
    }
}

int cargarArchivo(Coleccion *coleccion) {
    FILE *archivo = fopen(ARCHIVO_DATOS, "rb");
    int mayorId = 0;

    inicializarColeccion(coleccion);

    if (archivo == NULL) {
        return 0;
    }

    int cantidadLeida = 0;

    if (fread(&cantidadLeida, sizeof(int), 1, archivo) != 1) {
        fclose(archivo);
        return 0;
    }

    if (cantidadLeida < 0 || cantidadLeida > MAX_ITEMS) {
        fclose(archivo);
        return 0;
    }

    if (cantidadLeida > 0) {
        Item *temp = (Item *)calloc(cantidadLeida, sizeof(Item));

        if (temp == NULL) {
            fclose(archivo);
            printf("Error: no se pudo asignar memoria al cargar archivo.\n");
            exit(1);
        }

        if (fread(temp, sizeof(Item), cantidadLeida, archivo) != (size_t)cantidadLeida) {
            free(temp);
            fclose(archivo);
            return 0;
        }

        free(coleccion->items);
        coleccion->items = temp;
        coleccion->cantidad = cantidadLeida;

        for (int i = 0; i < coleccion->cantidad; i++) {
            if (coleccion->items[i].id > mayorId) {
                mayorId = coleccion->items[i].id;
            }
        }

        coleccion->siguienteId = mayorId + 1;
    }

    fclose(archivo);
    return 1;
}

int guardarArchivo(const Coleccion *coleccion) {
    FILE *archivo = fopen(ARCHIVO_DATOS, "wb");

    if (archivo == NULL) {
        return 0;
    }

    fwrite(&coleccion->cantidad, sizeof(int), 1, archivo);

    if (coleccion->cantidad > 0) {
        fwrite(coleccion->items, sizeof(Item), coleccion->cantidad, archivo);
    }

    fclose(archivo);
    return 1;
}

void liberarColeccion(Coleccion *coleccion) {
    free(coleccion->items);
    coleccion->items = NULL;
    coleccion->cantidad = 0;
    coleccion->siguienteId = 1;
}

int agregarItem(Coleccion *coleccion, Item nuevo) {
    Item *temp = NULL;

    if (coleccion->cantidad >= MAX_ITEMS) {
        return 0;
    }

    temp = (Item *)realloc(coleccion->items, (coleccion->cantidad + 1) * sizeof(Item));

    if (temp == NULL) {
        return 0;
    }

    coleccion->items = temp;
    nuevo.id = coleccion->siguienteId;

    coleccion->items[coleccion->cantidad] = nuevo;
    coleccion->cantidad++;
    coleccion->siguienteId++;

    return 1;
}

int modificarItem(Coleccion *coleccion, int indice, Item nuevo) {
    if (indice < 0 || indice >= coleccion->cantidad) {
        return 0;
    }

    nuevo.id = coleccion->items[indice].id;
    coleccion->items[indice] = nuevo;

    return 1;
}

int eliminarItem(Coleccion *coleccion, int indice) {
    if (indice < 0 || indice >= coleccion->cantidad) {
        return 0;
    }

    for (int i = indice; i < coleccion->cantidad - 1; i++) {
        coleccion->items[i] = coleccion->items[i + 1];
    }

    coleccion->cantidad--;

    if (coleccion->cantidad == 0) {
        free(coleccion->items);
        coleccion->items = (Item *)calloc(1, sizeof(Item));

        if (coleccion->items == NULL) {
            printf("Error: no se pudo reasignar memoria.\n");
            exit(1);
        }
    } else {
        Item *temp = (Item *)realloc(coleccion->items, coleccion->cantidad * sizeof(Item));

        if (temp != NULL) {
            coleccion->items = temp;
        }
    }

    return 1;
}

int buscarIndicePorId(const Coleccion *coleccion, int id) {
    for (int i = 0; i < coleccion->cantidad; i++) {
        if (coleccion->items[i].id == id) {
            return i;
        }
    }

    return -1;
}

int buscarIndicePorTitulo(const Coleccion *coleccion, const char *texto, int inicio) {
    if (inicio < 0) {
        inicio = 0;
    }

    for (int i = inicio; i < coleccion->cantidad; i++) {
        if (contieneTexto(coleccion->items[i].titulo, texto)) {
            return i;
        }
    }

    return -1;
}

int contieneTexto(const char *texto, const char *busqueda) {
    char a[MAX_TITULO];
    char b[MAX_TITULO];

    if (texto == NULL || busqueda == NULL || strlen(busqueda) == 0) {
        return 0;
    }

    strncpy(a, texto, MAX_TITULO - 1);
    strncpy(b, busqueda, MAX_TITULO - 1);

    a[MAX_TITULO - 1] = '\0';
    b[MAX_TITULO - 1] = '\0';

    for (int i = 0; a[i] != '\0'; i++) {
        a[i] = (char)tolower((unsigned char)a[i]);
    }

    for (int i = 0; b[i] != '\0'; i++) {
        b[i] = (char)tolower((unsigned char)b[i]);
    }

    return strstr(a, b) != NULL;
}

Reporte generarReporte(const Coleccion *coleccion) {
    Reporte reporte = {0, 0, 0, 0, 0, 0};

    reporte.total = coleccion->cantidad;

    for (int i = 0; i < coleccion->cantidad; i++) {
        if (coleccion->items[i].estado == DISPONIBLE) {
            reporte.disponibles++;
        } else if (coleccion->items[i].estado == PRESTADO) {
            reporte.prestados++;
        }

        if (coleccion->items[i].tipo == TIPO_LIBRO) {
            reporte.libros++;
        } else if (coleccion->items[i].tipo == TIPO_REVISTA) {
            reporte.revistas++;
        } else if (coleccion->items[i].tipo == TIPO_VIDEOJUEGO) {
            reporte.videojuegos++;
        }
    }

    return reporte;
}

const char *estadoTexto(Estado estado) {
    switch (estado) {
        case DISPONIBLE:
            return "DISPONIBLE";
        case PRESTADO:
            return "PRESTADO";
        default:
            return "DESCONOCIDO";
    }
}

const char *tipoTexto(TipoItem tipo) {
    switch (tipo) {
        case TIPO_LIBRO:
            return "LIBRO";
        case TIPO_REVISTA:
            return "REVISTA";
        case TIPO_VIDEOJUEGO:
            return "VIDEOJUEGO";
        default:
            return "SIN TIPO";
    }
}
