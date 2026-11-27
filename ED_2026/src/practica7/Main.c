#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Nodo.h"
#include "Pila.h"
#include "heap.h"
#include "Arbol.h"
#include "Funciones.h"

int main(void)
{
    Heap heap = {NULL, 0, HEAPMIN, compararDocumento};
    int opcion = -1;
    srand((unsigned int)time(NULL));

    do {
        mostrarPrimerosCinco(&heap);
        printf("\nPrioridad actual: %s", heap.type == HEAPMIN ? "Minimo" : "Maximo");
        printf("\n\nMenu Practica 7");
        printf("\n0. Cambiar prioridad");
        printf("\n1. Mostrar cola de impresion");
        printf("\n2. Agregar archivo");
        printf("\n3. Procesar/Imprimir archivo");
        printf("\n4. Eliminar archivo");
        printf("\n5. Eliminar todos los archivos");
        printf("\n6. Terminar programa");
        printf("\nQue opcion deseas realizar: ");
		scanf("%d",&opcion);
        switch(opcion) {
            case 0:
                cambiarPrioridad(&heap);
                break;
            case 1:
                mostrarCola(&heap);
                break;
            case 2:
                agregarArchivo(&heap);
                break;
            case 3:
                procesarArchivo(&heap);
                break;
            case 4:
                eliminarArchivo(&heap);
                break;
            case 5:
                eliminarTodos(&heap);
                break;
            case 6:
                liberarDatosHeap(&heap, free);
                printf("\nSe libero la memoria. Saliste del programa\n");
                break;
            default:
                printf("\nOpcion incorrecta\n");
        }
    } while(opcion != 6);
    return 0;
}
