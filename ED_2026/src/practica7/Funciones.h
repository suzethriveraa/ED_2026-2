#ifndef FUNCIONES_H
#define FUNCIONES_H
#include "heap.h"

int compararDocumento(void*,void*);
void imprimirDocumento(void*);
Documento *crearDocumento(void);
void mostrarPrimerosCinco(Heap *heap);
void mostrarCola(Heap *heap);
void agregarArchivo(Heap *heap);
void procesarArchivo(Heap *heap);
void eliminarArchivo(Heap *heap);
void eliminarTodos(Heap *heap);
void cambiarPrioridad(Heap *heap);
#endif
