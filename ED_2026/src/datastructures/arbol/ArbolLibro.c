#include "ArbolLibro.h"
#include <stdio.h>
#include <stdlib.h>
/* Arbol binario de busqueda, insercion y recorrido sin recursividad. */
int insertarArbol(Arbol *a,Libro *libro)
{
    Nodoa **lugar=&a->raiz;
    while(*lugar)
    {
        int c=a->comparar(libro,(*lugar)->dato);
        if(c==0)
        {
            return 1;
        }
        lugar=c<0 ? &(*lugar)->izq : &(*lugar)->dch;
    }
    Nodoa *nuevo=calloc(1,sizeof(Nodoa));
    if(!nuevo)
    {
        return 0;
    }
    nuevo->dato=libro;
    *lugar=nuevo;
    a->cantidad++;
    return 1;
}
void imprimirArbolOrdenado(Arbol *a)
{
    if(!a->raiz)
    {
        printf("\nNo se encontraron libros.\n");
        return;
    }
    Nodoa **pila=malloc(a->cantidad*sizeof(Nodoa*));
    if(!pila)
    {
        printf("\nNo se pudo reservar memoria para mostrar resultados.\n");
        return;
    }
    size_t cima=0;
    Nodoa *actual=a->raiz;
    printf("\n%-18s | %-41s | %-25s | %-4s | Estado\n","ISBN","Titulo","Autor","Anio");
    while(actual || cima>0)
    {
        while(actual)
        {
            pila[cima++]=actual;
            actual=actual->izq;
        }
        actual=pila[--cima];
        imprimirLibro(actual->dato);
        printf("\n");
        actual=actual->dch;
    }
    printf("Total: %zu libro(s).\n",a->cantidad);
    free(pila);
}
void liberarArbol(Arbol *a)
{
    if(!a->raiz)
    {
        return;
    }
    Nodoa **pila=malloc(a->cantidad*sizeof(Nodoa*));
    if(!pila)
    {
        return;
    }
    size_t cima=0;
    pila[cima++]=a->raiz;
    while(cima)
    {
        Nodoa *n=pila[--cima];
        if(n->izq)
        {
            pila[cima++]=n->izq;
        }
        if(n->dch)
        {
            pila[cima++]=n->dch;
        }
        free(n);
    }
    free(pila);
    a->raiz=NULL;
    a->cantidad=0;
}
