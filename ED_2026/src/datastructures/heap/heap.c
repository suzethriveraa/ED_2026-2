#include "heap.h"

static void bajarDesde(Heap *heap, size_t padre)
{
    while(padre < heap->cant) {
        size_t izq = 2 * padre + 1;
        size_t der = 2 * padre + 2;
        size_t cambio = padre;
        if(izq < heap->cant &&
           heap->comparar(heap->datos[izq], heap->datos[cambio]) == heap->type)
            cambio = izq;
        if(der < heap->cant &&
           heap->comparar(heap->datos[der], heap->datos[cambio]) == heap->type)
            cambio = der;
        if(cambio == padre) break;
        void *aux = heap->datos[padre];
        heap->datos[padre] = heap->datos[cambio];
        heap->datos[cambio] = aux;
        padre = cambio;
    }
}

void insertarHeap(Heap *heap, void *dato)
{
    if(!agregarHeap(heap, dato))
        printf("\nNo se pudo reservar memoria para el heap\n");
}

int agregarHeap(Heap *heap, void *dato)
{
    void **aux = realloc(heap->datos, (heap->cant + 1) * sizeof(void*));
    if(aux == NULL) return 0;
    heap->datos = aux;
    heap->datos[heap->cant++] = dato;
    heapify_up(heap);
    return 1;
}

void *removerHeap(Heap *heap)
{
    if(heap->cant == 0) return NULL;
    void *dato = heap->datos[0];
    heap->cant--;
    if(heap->cant == 0) {
        free(heap->datos);
        heap->datos = NULL;
        return dato;
    }
    heap->datos[0] = heap->datos[heap->cant];
    heapify_down(heap);
    return dato;
}

void imprimirHeap(Heap *heap, fn_imprimir imprimir)
{
    if(heap->cant == 0) {
        printf("\nLa cola esta vacia\n");
        return;
    }
    printf("\nArreglo:\n");
    for(size_t i = 0; i < heap->cant; i++) {
        printf("%zu. ", i + 1);
        imprimir(heap->datos[i]);
        printf("\n");
    }
}

void intercambios(Heap *heap, Pila pila, int *arrNum)
{
    (void)arrNum;
    while(!pilaVacia(pila)) {
        int *indice = pop(&pila);
        if(indice != NULL && *indice >= 0 && (size_t)*indice < heap->cant)
            bajarDesde(heap, (size_t)*indice);
    }
}

void heapify_up(Heap *heap)
{
    if(heap->cant < 2) return;
    for(size_t i = heap->cant / 2; i > 0; i--)
        bajarDesde(heap, i - 1);
}

void heapify(Heap *heap)
{
    heapify_up(heap);
}

void heapify_down(Heap *heap)
{
    if(heap->cant > 1) bajarDesde(heap, 0);
}

void *eliminarIndiceHeap(Heap *heap, size_t indice)
{
    if(indice >= heap->cant) return NULL;
    void *dato = heap->datos[indice];
    heap->cant--;
    if(heap->cant == 0) {
        free(heap->datos);
        heap->datos = NULL;
        return dato;
    }
    if(indice < heap->cant) heap->datos[indice] = heap->datos[heap->cant];
    heapify_up(heap);
    return dato;
}

void liberarDatosHeap(Heap *heap, fn_free liberar)
{
    for(size_t i = 0; i < heap->cant; i++)
        if(liberar != NULL) liberar(heap->datos[i]);
    free(heap->datos);
    heap->datos = NULL;
    heap->cant = 0;
}
