#ifndef UI_H
#define UI_H

#include "raylib.h"
#include "biblioteca.h"

#define COLOR_FONDO     (Color){245, 247, 250, 255}
#define COLOR_BARRA     (Color){30, 48, 80, 255}
#define COLOR_PANEL     (Color){255, 255, 255, 255}
#define COLOR_LINEA     (Color){205, 213, 225, 255}
#define COLOR_TEXTO     (Color){35, 45, 65, 255}
#define COLOR_SUAVE     (Color){230, 235, 245, 255}

typedef struct {
    Rectangle rect;
    const char *texto;
    Color color;
} Boton;

typedef struct {
    Rectangle rect;
    char *texto;
    int maximo;
    int activo;
    int soloNumeros;
} CampoTexto;

int botonPresionado(Boton boton);
void dibujarBoton(Boton boton);
void dibujarEncabezado(void);
void dibujarPanel(Rectangle rect, const char *titulo);
void dibujarCampoTexto(CampoTexto campo, const char *etiqueta);
void actualizarCampoTexto(CampoTexto *campo);
void dibujarTabla(const Coleccion *coleccion, int scroll, int indiceSeleccionado);
void dibujarFicha(Item item, Rectangle rect);
void dibujarReporte(Reporte reporte, Rectangle rect);
void dibujarMensaje(const char *mensaje, Color color);
void dibujarBarraProgreso(const char *texto, float progreso);
void dibujarSelectorTipo(TipoItem tipo);
void dibujarSelectorEstado(Estado estado);
Color colorEstado(Estado estado);
void copiarTextoLimitado(char *destino, const char *origen, int maximo);
void textoCorto(const char *origen, char *destino, int maximoCaracteres);
int textoAEntero(const char *texto);
void limpiarFormulario(char *titulo, char *autor, char *anio, char *genero);

#endif
