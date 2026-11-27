#include "ListaD.h"

ListaD inicializarListaD(void){
		return (ListaD){
        .inicio = NULL,
        .fin = NULL,
        .cant = 0
    };
}   


void insertarFinalD(ListaD *lista, void *dato)
{
    Nodod *nuevo = crearNodod(dato);
    if (!lista->inicio){
        lista->inicio = nuevo;
        lista->fin = nuevo;
    }
    else{
        nuevo->ant = lista->fin;
        lista->fin->sig = nuevo;
        lista->fin = nuevo;
    }
    lista->cant++;
}   

void imprimirListaD(ListaD lista, fn_imprimir imprimir){
    Nodod *aux = lista.inicio;
    if (!aux){
        printf("\nLista vacia");
        return;
    }

    while (aux){
        imprimir(aux->dato);
        printf("\n");
        aux = aux->sig;
    }
}   
void insertarPosicionD(ListaD *lista, void *dato, int posicion){
    Nodod *nuevo = crearNodod(dato);
    if (posicion == 0){
        nuevo->sig = lista->inicio;
        if (lista->inicio){
            lista->inicio->ant = nuevo;
        }
        else{
            lista->fin = nuevo;
        }
        lista->inicio = nuevo;
        lista->cant++;
        return;
    }

    Nodod *aux = lista->inicio;

    for (int i = 0; i < posicion - 1; i++){
        aux = aux->sig;
    }
    nuevo->sig = aux->sig;
    nuevo->ant = aux;
    if (aux->sig){
        aux->sig->ant = nuevo;
    }
    else{
        lista->fin = nuevo;
    }
    aux->sig = nuevo;
    lista->cant++;
}
void eliminarPosicionD(ListaD *lista, int posicion)
{
    if (!lista->inicio){
        return;
    }
    Nodod *aux = lista->inicio;
    for (int i = 0; i < posicion; i++){
        aux = aux->sig;
    }
    if (aux->ant){
        aux->ant->sig = aux->sig;
    }
    else{
        lista->inicio = aux->sig;
    }
    if (aux->sig){
        aux->sig->ant = aux->ant;
    }
    else{
        lista->fin = aux->ant;
    }
    free(aux);
    lista->cant--;
}