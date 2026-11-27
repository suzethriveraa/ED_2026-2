//archivo main 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Lista.h"
#include "Alumno.h"
#include "Nodo.h"

int main(void){
	int opcion;
	//cómo está la lista inicializada 
	Lista lista = inicializarLista();
	lista.orden = ASCENDENTE; 
	lista.comparar = compararMatricula; //en caso de que halla una duplicada
	do{
	printf("\nPrograma de Alumnos :D");
	printf("\n1. Registrar Alumno: ");
	printf("\n2. Desplegar alumnos: ");
	printf("\n3. Reordenar: ");
	printf("\n4.Buscar alumno: ");
	printf("\n5. Borrar alumno: ");
	printf("\n6. Salir del programa c:");
	printf("\nSeleccione opcion: ");
	scanf("%d",&opcion);
	
	switch(opcion){
		case 1: 
		crearAlumno(&lista);
		//if(buscarDato(lista,nuevo,compararMatricula)){ //verificamos que no exista
		//	printf("\nLa matricula ya existe. Ingrsa otra.");
		//	free(nuevo);
		//}
		//else{
		//	insertarOrdenado(&lista,nuevo); //sino ordena
		break;
		case 2: 
		imprimirLista(lista,imprimirAlumno);
		break;
		case 3: 
		reordenarAlumnos(&lista);
		break;
		case 4: 
		buscarAlumno(lista);
		break;
		case 5:
		eliminarAlumno(&lista);
		break;
		case 6:
		eliminarLista(&lista);
		printf("\nSaliste del programa :D");
		break;
		default:
		printf("\nOpcion no vlida.Ingresa una nueva");
		break;
		}
	
	}while(opcion!=6);
	return 0;
}
