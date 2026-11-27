#ifndef HEAP_H
#define HEAP_H

#include <stdio.h>
#include <stdlib.h>
#include "Nodo.h"
#include "Pila.h"

typedef enum {
    HEAPMIN = -1,
    HEAPMAX = 1
} HeapType;

typedef struct {
    void **datos;
    size_t cant;
    HeapType type;
    fn_comparar comparar;
} Heap;

// Funciones proporcionadas por el profe
void insertarHeap(Heap*, void*);
void *removerHeap(Heap*);
void imprimirHeap(Heap*, fn_imprimir);
void intercambios(Heap*, Pila, int*);
void heapify_up(Heap*);
void heapify(Heap*);
void heapify_down(Heap*);

int agregarHeap(Heap*, void*);
void *eliminarIndiceHeap(Heap*, size_t);
void liberarDatosHeap(Heap*, fn_free);
#endif
