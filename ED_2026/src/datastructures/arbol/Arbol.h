#ifndef ARBOL_H
#define ARBOL_H

#include <stdlib.h>
#include <Nodo.h>

typedef struct Arbol
{
    Nodoa *raiz;
}Arbol;

typedef enum
{
    PREORDEN,
    ORDEN,
    INVERSO,
    POSTORDEN
}TipoOrden;

size_t altura(Arbol arbol);
size_t alturaI(Arbol arbol);

void preordenI(Arbol arbol, fn_imprimir imprimir);
void ordenI(Arbol arbol, fn_imprimir imprimir);
void postordenI(Arbol arbol, fn_imprimir imprimir);

void preorden(Nodoa *raiz, fn_imprimir imprimir);
void orden(Nodoa *raiz, fn_imprimir imprimir);
void inverso(Nodoa *raiz, fn_imprimir imprimir);
void postorden(Nodoa *raiz, fn_imprimir imprimir);

void imprimirOrden(Arbol arbol, fn_imprimir imprimir, int opcion);
void imprimir_arbol(Nodoa *nodo, int nivel, fn_imprimir imprimir);
void imprimirArbol(Arbol arbol, fn_imprimir imprimir);

void crearArbolExpresion(Arbol *arbol, char postfix[]);
void mostrarExpresion(Arbol *arbol);
void evaluarExpresion(Arbol *arbol);
void imprimirLetra(void *dato);
void liberarArbol(Arbol *arbol);

#endif