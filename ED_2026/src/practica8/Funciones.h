#ifndef FUNCIONES_H
#define FUNCIONES_H
#include "Libro.h"
#include "HashQ.h"
#include "ArbolLibro.h"
typedef enum
{
    ISBN,TITULO,AUTOR,ANIO,INICIAL_TITULO,INICIAL_AUTOR,TOTAL_TABLAS
}
TipoIndice;
typedef struct
{
    HashQTable tablas[TOTAL_TABLAS];
    Acervo acervo;
}
Biblioteca;
int iniciarBiblioteca(Biblioteca *b);
void liberarBiblioteca(Biblioteca *b);
int leerNumero(const char *mensaje,int *numero);
void buscarPorISBN(Biblioteca *b);
void buscarPorTitulo(Biblioteca *b);
void buscarPorAutor(Biblioteca *b);
void buscarAnios(Biblioteca *b);
void eliminarPorISBN(Biblioteca *b);
#endif
