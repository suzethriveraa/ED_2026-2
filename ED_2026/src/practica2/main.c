#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <ListaD.h>
#include "Cancion.h"

int main(void)
{
    int option;
    Canciones canciones = cargarCanciones();
    ListaD lista = inicializarListaD();
    Nodod *actual = NULL;
    int bucle = 0;
		do{
		mostrarReproduccion(lista,actual,bucle);
        printf("\n\r");
        printf("\n\r");
        printf("\n\r [0] BUCLE");
        printf("\n\r [1] ANTERIOR");
        printf("\n\r [2] SIGUIENTE");
        printf("\n\r [3] AGREGAR CANCION");
        printf("\n\r [4] MOSTRAR LISTA DE REPRODUCCION");
        printf("\n\r [5] QUITAR CANCION");
        printf("\n\r [6] REINICIAR REPRODUCCION");
        printf("\n\r [7] TERMINAR PROGRAMA");

        printf("\n\r Escoge opcion: ");
        scanf("%d", &option);
       // clear_buffer();
        switch (option)
        {
            case 0:
            //bucle
			cambiarBucle(&bucle);
			break;

            case 1:
			//cancion anterior
			cancionAnterior(lista,&actual,bucle);
			break;
			case 2:
			//cancion siguiente
			cancionSiguiente(lista,&actual,bucle);
			break;
            case 3:
            //agregar cancion
			agregarCancion(&lista,&actual,canciones);
			break;
            case 4:
            //lista de reproduccion mostrar
			mostrarListaReproduccion(lista);
			break;
            case 5:
			//borrar cancion
			quitarCancion(&lista,&actual);
			break;
            case 6:
            //reiniciaar playylist
			reiniciarReproduccion(lista,&actual);
			break;
            case 7:
               printf("\n FIN DE PROGRAMA \n\r");
                break;
            default:
                printf("\nOpcion no valida");
                break;
        }
	}while(option!=7);
    return 0;
}