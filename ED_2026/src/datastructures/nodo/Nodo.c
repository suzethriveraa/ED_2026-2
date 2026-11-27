#include "Nodo.h"
#include <stdio.h>
Nodo* crearNodo(void *dato)
{
	Nodo *nuevo = calloc(1,sizeof(Nodo));
	nuevo->dato = dato;
	return nuevo;
}

void swapNodo(Nodo *a,Nodo *b)
{
	void *aux = a->dato;
	a->dato = b->dato;
	b->dato = aux;
}


Nodod* crearNodod(void *dato)
{	
	Nodod *nuevo = calloc(1,sizeof(Nodod));
	nuevo->dato = dato;
	return nuevo;
	
}
void swapNodod(Nodod *a,Nodod *b)
{
	void *aux = a->dato;
	a->dato = b->dato;
	b->dato = aux;	
}


//void swapNodoa(Nodoa *a,Nodoa *b)
//{
//	void *aux = a->dato;
//	a->dato = b->dato;
//	b->dato = aux;		
//}
 Nodoa *crearNodoa(int numero){
		Nodoa *nuevo = malloc(sizeof(Nodoa));
		if(nuevo==NULL){
			printf("\nNo se pudo crear la memoria");
			return NULL;
		}
		nuevo ->dato = numero;
		nuevo ->izq = NULL;
		nuevo->der = NULL;
		nuevo->padre = NULL;
		return nuevo;
	}
	
NodoHeap *crearNodoHeap(Documento *documento)
{
    NodoHeap *nuevo = calloc(1, sizeof(NodoHeap));
    if(nuevo != NULL) nuevo->dato = documento;
    return nuevo;
}
