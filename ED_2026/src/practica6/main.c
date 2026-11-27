#include <stdio.h>
#include <stdlib.h>
#include <Arbol.h>
#include "Funciones.h"

int main()
{
    Arbol arbol;
    arbol.raiz = NULL;

    char expresion[200];
    char postfix[200];
    int opcion;

    do
    {
        printf("\nMenu Practica 6\n");
        printf("0. Capturar expresion\n");
        printf("1. Imprimir arbol de expresion\n");
        printf("2. Evaluar expresion\n");
        printf("3. Terminar programa\n");
        printf("\nSelecciona una opcion: ");
        scanf("%d", &opcion);

        switch(opcion)
        {
            case 0:
                printf("\nIngresa la expresion: ");
                scanf(" %199[^\n]", expresion);

                if(convertirPostfix(expresion, postfix))
                {
                    if(arbol.raiz != NULL)
                    {
                        liberarArbol(&arbol);
                    }

                    crearArbolExpresion(&arbol, postfix);
                    printf("\nPostfix: %s\n", postfix);
                }
                else
                {
                    printf("\nExpresion no valida\n");
                }
                break;

            case 1:
                if(arbol.raiz != NULL)
                {
                    imprimirArbol(arbol, imprimirLetra);
                    printf("\n");
                }
                else
                {
                    printf("\nNo hay arbol\n");
                }
                break;

            case 2:
                evaluarExpresion(&arbol);
                break;

            case 3:
                liberarArbol(&arbol);
                printf("\nPrograma terminado\n");
                break;

            default:
                printf("\nOpcion no valida\n");
        }

    }while(opcion != 3);

    return 0;
}