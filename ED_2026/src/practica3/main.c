#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <Pila.h>
#include <Cola.h>
#include "Funciones.h"
void imprimir(void *);
void palindromo(void);
void verificarParentesis(void);
int main(void)
{
	int opcion;
	do{
		printf("\nMenu de palindromo");
		printf("\n1.Palindromo");
		printf("\n2. Verificacion de parentesis");
		printf("\n3.Terminar ejecucion");
		printf("\nQue opcion deseas realizar: ");
		scanf("%d",&opcion);
		getchar();
		switch(opcion){
			case 1:
			palindromo();
			break;
			case 2: 
			printf("\nVerificacion de parentesis");
			verificarParentesis();
			break;
			case 3:
			printf("\nSaliendo del programa");
			break;
			default:
			printf("\nOpcion no valida, intente con otra opcion");
		}
	}while(opcion!=3);
	return 0;
	}


