#ifndef ARBOLHEAP_H
#define ARBOLHEAP_H

#include "Nodo.h"
#include "heap.h"

typedef struct ArbolHeap
{
    NodoHeap *raiz;
    NodoHeap **nodos;
    size_t cant;
}ArbolHeap;

int crearArbolHeap(ArbolHeap *arbol, Heap *heap);
void mostrarArbolHeap(ArbolHeap *arbol);
void liberarArbolHeap(ArbolHeap *arbol);

#endif