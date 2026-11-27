#ifndef FUNCIONES_H
#define FUNCIONES_H
#include <stdio.h>
#include <stdlib.h>
#include <Pila.h>
#include <Nodo.h>
#include <Arbol.h>

	void insertarArbol(Arbol *arbol, int numero);
	//insertar dato en arbol
	//eliminar dato de arbol
	void eliminarDatoA(Arbol *arbol,int numero);
	//equilibrar arbol
	void equilibrarArbol(Arbol *arbol);
	//imprimir arbol / mostrar
	void mostrarArbol(Arbol *arbol);
	//liberar 
	void liberarArbol(Arbol *arbol);
	int convertirPostfix(char expresion[], char postfix[]);
	
#endif
	
	
	