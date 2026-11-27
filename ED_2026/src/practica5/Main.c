#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>
#include <Arbol.h>
#include "Funciones.h"

int main(void)
{
    Arbol arbol;
    arbol.raiz = NULL;

    int opcion = 0;
    int numero;

    do
    {
        printf("\nMenu Practica 5");
        printf("\n1. Insertar en arbol");
        printf("\n2. Eliminar dato del arbol");
        printf("\n3. Equilibrar arbol");
        printf("\n4. Mostrar arbol");
        printf("\n5. Terminar programa");
        printf("\nQue opcion deseas realizar: ");
        scanf("%d", &opcion);

        switch(opcion)
        {
            case 1:
                printf("\nIngresa un numero: ");
                scanf("%d", &numero);
                insertarArbol(&arbol, numero);
                break;

            case 2:
                printf("\nNumero que deseas eliminar: ");
                scanf("%d", &numero);
                eliminarDatoA(&arbol, numero);
                break;

            case 3:
                equilibrarArbol(&arbol);
                break;

            case 4:
                mostrarArbol(&arbol);
                break;

            case 5:
                liberarArbol(&arbol);
                printf("\nSaliste del programa");
                break;

            default:
                printf("\nOpcion incorrecta");
                break;
        }

    }while(opcion != 5);

    return 0;
}