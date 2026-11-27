#include <stdio.h>
#include <stdlib.h>
#include "ArbolHeap.h"

int crearArbolHeap(ArbolHeap *arbol, Heap *heap)
{
    arbol->raiz = NULL;
    arbol->nodos = NULL;
    arbol->cant = 0;
    if(heap->cant == 0) return 1;
    arbol->nodos = calloc(heap->cant, sizeof(NodoHeap*));
    if(arbol->nodos == NULL) return 0;
    for(size_t i = 0; i < heap->cant; i++) {
        arbol->nodos[i] = crearNodoHeap((Documento*)heap->datos[i]);
        if(arbol->nodos[i] == NULL) {
            for(size_t j = 0; j < i; j++) free(arbol->nodos[j]);
            free(arbol->nodos);
            arbol->nodos = NULL;
            return 0;
        }
    }
    arbol->cant = heap->cant;
    arbol->raiz = arbol->nodos[0];
    for(size_t i = 0; i < heap->cant; i++) {
        size_t izq = 2*i + 1;
        size_t der = 2*i + 2;
        if(izq < heap->cant) {
            arbol->nodos[i]->izq = arbol->nodos[izq];
            arbol->nodos[izq]->padre = arbol->nodos[i];
        }
        if(der < heap->cant) {
            arbol->nodos[i]->der = arbol->nodos[der];
            arbol->nodos[der]->padre = arbol->nodos[i];
        }
    }
    return 1;
}

// Muestra las ramas derechas primero, como el formato de imprimir_arbol
// proporcionado en clase, sin utilizar recursion.
typedef struct {
    NodoHeap *nodo;
    int nivel;
    int etapa;
} PasoArbol;

void mostrarArbolHeap(ArbolHeap *arbol)
{
    printf("\nArbol:\n");
    if(arbol->raiz == NULL) {
        printf("El arbol esta vacio\n");
        return;
    }

    PasoArbol *pila = malloc(arbol->cant * sizeof(PasoArbol));
    if(pila == NULL) {
        printf("No se pudo mostrar el arbol\n");
        return;
    }

    size_t cima = 0;
    pila[cima++] = (PasoArbol){arbol->raiz, 0, 0};

    while(cima > 0) {
        PasoArbol *paso = &pila[cima - 1];
        NodoHeap *nodo = paso->nodo;
        int nivel = paso->nivel;

        if(paso->etapa == 0) {
            printf(" ");
            printf("%s - %d paginas", nodo->dato->nombre, nodo->dato->paginas);
            paso->etapa = 1;
        }
        else if(paso->etapa == 1) {
            paso->etapa = 2;
            if(nodo->der != NULL) {
                printf("\n");
                for(int i = 0; i < nivel + 1; i++) {
                    if(i == nivel) printf(" |____R ");
                    else printf(" |      ");
                }
                pila[cima++] = (PasoArbol){nodo->der, nivel + 1, 0};
            }
        }
        else if(paso->etapa == 2) {
            paso->etapa = 3;
            if(nodo->izq != NULL) {
                printf("\n");
                for(int i = 0; i < nivel + 1; i++)
                    printf(" |      ");
                printf("\n");
                for(int i = 0; i < nivel + 1; i++) {
                    if(i == nivel) printf(" |____L ");
                    else printf(" |      ");
                }
                pila[cima++] = (PasoArbol){nodo->izq, nivel + 1, 0};
            }
        }
        else {
            cima--;
        }
    }
    printf("\n");
    free(pila);
}

void liberarArbolHeap(ArbolHeap *arbol)
{
    if(arbol->nodos != NULL) {
        // Los documentos son propiedad del heap; solo se liberan los nodos del arbol.
        for(size_t i = 0; i < arbol->cant; i++) free(arbol->nodos[i]);
        // En caso de fallar una reserva antes de establecer cant, liberar
        // los nodos ya reservados se maneja en crearArbolHeap.
        free(arbol->nodos);
    }
    arbol->nodos = NULL;
    arbol->raiz = NULL;
    arbol->cant = 0;
}
