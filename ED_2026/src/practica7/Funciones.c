#include <stdio.h>
#include <stdlib.h>
#include "Funciones.h"
#include "ArbolHeap.h"

int compararDocumento(void *pa, void *pb)
{
    Documento *a = pa;
    Documento *b = pb;
    if(a->paginas < b->paginas)
    {
        return -1;
    }

    if(a->paginas > b->paginas)
    {
        return 1;
    }
    return 0;
}

void imprimirDocumento(void *dato)
{
    Documento *doc = dato;
    printf("%s - %d paginas", doc->nombre, doc->paginas);
}

Documento *crearDocumento(void)
{
    static int numero = 1;
    Documento *doc = malloc(sizeof(Documento));

    if(doc == NULL)
    {
        return NULL;
    }

    snprintf(doc->nombre, sizeof(doc->nombre), "doc_%d", numero);
    doc->paginas = rand() % 100 + 1;
    numero++;

    return doc;
}

void mostrarPrimerosCinco(Heap *heap)
{
    printf("\nPrimeros 5 archivos :D\n");

    if(heap->cant == 0)
    {
        printf("No hay archivos en espera\n");
        return;
    }

    size_t cantidad = heap->cant;

    if(cantidad > 5)
    {
        cantidad = 5;
    }

    for(size_t i = 0; i < cantidad; i++)
    {
        printf("%zu. ", i + 1);
        imprimirDocumento(heap->datos[i]);
        printf("\n");
    }
}

void mostrarCola(Heap *heap)
{
    if(heap->cant == 0) {
        printf("\nNo existen archivos en la cola\n");
        return;
    }
    imprimirHeap(heap, imprimirDocumento);
    ArbolHeap arbol = {NULL, NULL, 0};
    if(!crearArbolHeap(&arbol, heap)) {
        printf("\nNo se pudo reservar memoria para el arbol\n");
        return;
    }
    mostrarArbolHeap(&arbol);
    liberarArbolHeap(&arbol);
}

void agregarArchivo(Heap *heap)
{
    Documento *doc = crearDocumento();
    if(doc == NULL) {
        printf("\nNo se pudo crear el documento\n");
        return;
    }
    if(!agregarHeap(heap, doc)) {
        printf("\nNo se pudo agregar a la cola\n");
        free(doc);
        return;
    }
    printf("\nArchivo agregado: ");
    imprimirDocumento(doc);
    printf("\n");
}

void procesarArchivo(Heap *heap)
{
    Documento *doc = removerHeap(heap);
    if(doc == NULL) {
        printf("\nNo hay archivos para imprimir\n");
        return;
    }
    printf("\nImprimiendo: ");
    imprimirDocumento(doc);
    printf("\nArchivo procesado y retirado de la cola\n");
    free(doc);
}

void eliminarArchivo(Heap *heap)
{
    if(heap->cant == 0)
    {
        printf("\nLa cola esta vacia\n");
        return;
    }

    imprimirHeap(heap, imprimirDocumento);

    int numero;
    printf("\nNumero del documento que deseas eliminar: ");

    if(scanf("%d", &numero) != 1)
    {
        printf("\nNumero incorrecto\n");
        int caracter;
        while((caracter = getchar()) != '\n' && caracter != EOF)
        {
        }
        return;
    }

    if(numero < 1 || (size_t)numero > heap->cant)
    {
        printf("\nNo se encontro el documento\n");
        return;
    }

    Documento *doc = eliminarIndiceHeap(heap, (size_t)(numero - 1));
    printf("\nDocumento eliminado: ");
    imprimirDocumento(doc);
    printf("\n");
    free(doc);
}

void eliminarTodos(Heap *heap)
{
    if(heap->cant == 0) {
        printf("\nLa cola ya esta vacia\n");
        return;
    }
    liberarDatosHeap(heap, free);
    printf("\nTodos los documentos fueron eliminados\n");
}

void cambiarPrioridad(Heap *heap)
{
    heap->type = heap->type == HEAPMIN ? HEAPMAX : HEAPMIN;
    heapify_up(heap);
    printf("\nPrioridad cambiada a %s\n",
           heap->type == HEAPMIN ? "Minimo" : "Maximo");
}
