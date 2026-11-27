#ifndef ARBOLLIBRO_H
#define ARBOLLIBRO_H
#include "Libro.h"
typedef int (*CompararLibro)(const Libro*,const Libro*);
typedef struct Nodoa
{
    Libro *dato;
    struct Nodoa *izq,*dch;
}
Nodoa;
typedef struct
{
    Nodoa *raiz;
    CompararLibro comparar;
    size_t cantidad;
}
Arbol;
int insertarArbol(Arbol *arbol,Libro *libro);
void imprimirArbolOrdenado(Arbol *arbol);
void liberarArbol(Arbol *arbol);
#endif
