#ifndef LISTAD_H
#define LISTAD_H

#include <stdio.h>
#include <stdlib.h>
#include "Nodo.h"

typedef struct
{
    Nodod *inicio;
    Nodod *fin;
    size_t cant;
} ListaD;

ListaD inicializarListaD(void);
void insertarFinalD(ListaD *lista, void *dato);
void insertarPosicionD(ListaD *lista, void *dato, int posicion);
void eliminarPosicionD(ListaD *lista, int posicion);
void imprimirListaD(ListaD lista, fn_imprimir imprimir);

#endif