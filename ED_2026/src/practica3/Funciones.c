#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <Pila.h>
#include <Cola.h>
#include "Funciones.h"

void palindromo(void){
	
	Pila pila = inicializarPila(-1);	
	Cola cola = inicializarCola();
    char cadena[30];
	int esPalindromo = 1;
	inputCadena("\n Captura cadena: ",cadena,30);
	
	for(int i=0; cadena[i]!='\0' ; i++)
	{
		if(cadena[i]!= ' ' ){
		push(&pila, &cadena[i]);
		enqueue(&cola, &cadena[i]);
	}
	}
while(cola.cant > 0)
{
    char *datoCola = (char*)dequeue(&cola);
    char *datoPila = (char*)pop(&pila);

    char letraCola = *datoCola;
    char letraPila = *datoPila;

    if(letraCola >= 'A' && letraCola <= 'Z')
    {
        letraCola = letraCola + 32;
    }

    if(letraPila >= 'A' && letraPila <= 'Z')
    {
        letraPila = letraPila + 32;
    }

    if(letraCola != letraPila)
    {
        esPalindromo = 0;
        break;
    }
}
	if(esPalindromo){
		printf("\nLa cadena es palindromo");
	}
	else{
				printf("\nLa cadena no es palindromo");
	}

	eliminarCola(&cola, NULL);
    eliminarPila(&pila, NULL);
}
void verificarParentesis(void){
	Pila pila = inicializarPila(-1);
    char cadena[100];
    int valido = 1;

    inputCadena("\nCaptura cadena: ", cadena, 100);

    for(int i = 0; cadena[i] != '\0'; i++)
{
    if(cadena[i] == '(' ||
       cadena[i] == '[' ||
       cadena[i] == '{')
    {
        push(&pila, &cadena[i]);
    }

    else if(cadena[i] == ')' ||
            cadena[i] == ']' ||
            cadena[i] == '}')
    {
        char *apertura = (char*)pop(&pila);

        if(apertura == NULL)
        {
            valido = 0;
            break;
        }

        if((cadena[i] == ')' && *apertura != '(') ||
           (cadena[i] == ']' && *apertura != '[') ||
           (cadena[i] == '}' && *apertura != '{'))
        {
            valido = 0;
            break;
        }
    }
}
	if(!pilaVacia(pila)){
    valido = 0;
}	

	if(valido){
    printf("\nCadena valida\n");
}
	else{
    printf("\nCadena invalida\n");
}

    eliminarPila(&pila, NULL);
}