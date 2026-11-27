#ifndef NODO_H
#define NODO_H

#include <stdlib.h>
#define TRUE 1
#define FALSE 0
typedef void (*fn_free)(void*);
typedef int (*fn_comparar)(void*,void*);
typedef void (*fn_imprimir)(void*);

typedef enum
{
	DESCENDENTE = -1,
	NINGUNO = 0,
	ASCENDENTE = 1	
}Orden;

typedef struct nodo
{
	void *dato;
	struct nodo *sig;
}Nodo;

typedef struct nodod
{
	void *dato;
	struct nodod *sig;
	struct nodod *ant;
}Nodod;

	typedef struct Nodoa{
		int dato;
		struct Nodoa *izq;
		struct Nodoa *der;
		struct Nodoa *padre;
	}Nodoa;
	
Nodoa *crearNodoa(int numero);
Nodo* crearNodo(void *dato);
void swapNodo(Nodo*,Nodo*);
Nodod* crearNodod(void *dato);
void swapNodod(Nodod*,Nodod*);

// Nodo para representar cada documento en el arbol del heap.
typedef struct Documento {
    int id;
    char nombre[64];
    int paginas;
} Documento;

typedef struct NodoHeap {
    Documento *dato;
    struct NodoHeap *izq;
    struct NodoHeap *der;
    struct NodoHeap *padre;
} NodoHeap;

NodoHeap *crearNodoHeap(Documento *documento);
#endif