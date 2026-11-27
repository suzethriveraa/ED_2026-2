#ifndef CANCION_H
#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <string.h>
#include <ListaD.h>
#define MAXCADENA 200

typedef struct 
{
    char nombre[MAXCADENA];
    char autor[MAXCADENA];
    short int release_date;
}Cancion;

typedef struct
{
	Cancion *cancion;
	size_t cant;
}Canciones;


Canciones cargarCanciones(void); 
void imprimirCanciones(Canciones);
void imprimirCancion(void*);
void imprimirNombre(void*);
void cambiarBucle(int *bucle);
void cancionAnterior(ListaD lista, Nodod **actual, int bucle);
void cancionSiguiente(ListaD lista, Nodod  **actual, int bucle);
void agregarCancion(ListaD *lista, Nodod **actual, Canciones canciones);
void mostrarListaReproduccion(ListaD lista);
void quitarCancion(ListaD *lista, Nodod **actual);
void reiniciarReproduccion(ListaD lista, Nodod **actual);
void mostrarReproduccion(ListaD lista, Nodod *actual, int bucle);

#endif