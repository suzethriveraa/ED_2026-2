#include <stdio.h>
#include <stdlib.h>
#include <Pila.h>
#include <iostring.h>
#include "Laberinto.h"

Pila* resolverLab(Laberinto lab, Coordenada origen, Coordenada destino);
void imprimirCamino(Pila *pila);

int main(void)
{
    Laberinto lab = crear_laberinto();
    //Movimientos mov;
    Coordenada origen = {1,1};
    Coordenada destino = {25,24};
    unsigned int nuevasCoor = 0;

    inputEnteroSinSigno("\n Nuevas coordenadas? (1:SI 0:NO) : ", &nuevasCoor);

    if(nuevasCoor)
    {
        inputEntero("\n Captura Origen X: ", &origen.x);
        inputEntero(" Captura Origen Y: ", &origen.y);
        inputEntero("\n Captura Destino X: ", &destino.x);
        inputEntero(" Captura Destino Y: ", &destino.y);
    }


    if(origen.x < 0 || origen.x >= REN ||
       origen.y < 0 || origen.y >= COL ||
       destino.x < 0 || destino.x >= REN ||
       destino.y < 0 || destino.y >= COL)
    {
        printf("\nLas coordenadas estan fuera del laberinto :c\n");
        liberarLaberinto(lab);
        return 1;
    }


    if(lab[origen.x][origen.y] == 'x' ||
       lab[destino.x][destino.y] == 'x')
    {
        printf("\nA o B estan en una pared. Intenta con otras coordenadas.\n");
        liberarLaberinto(lab);
        return 1;
    }

    if(origen.x == destino.x && origen.y == destino.y)
    {
        printf("\nEl origen y el destino son iguales.\n");
        liberarLaberinto(lab);
        return 1;
    }

    setOrigen(lab, origen);
    setDestino(lab, destino);

    Pila *pila = resolverLab(lab, origen, destino);

    if(!pilaVacia(*pila))
    {
        printf("\n\nCamino encontrado:\n");
        imprimirCamino(pila);
    }
    else
    {
        printf("\n\nNo hay camino\n");
    }

    imprimirLab(lab);

    liberarLaberinto(lab);
    eliminarPila(pila, free);
    free(pila);

    printf("\n\n FIN DE PROGRAMA\n\n");

    return 0;
}

Pila* resolverLab(Laberinto lab, Coordenada origen, Coordenada destino)
{
    Pila *pila = crearPila();
    *pila = inicializarPila(-1);

    Coordenada *punto;
    Movimientos mov;

    punto = crearCoordenada(origen.x, origen.y);
    push(pila, punto);

    while(!pilaVacia(*pila))
    {
       
        printf("\n Presione enter para continuar....");
        clear_buffer();
        imprimirLab(lab);

        punto = (Coordenada*)peek(*pila);

        if(punto->x == destino.x && punto->y == destino.y)
        {
            printf("\nSe encontro el destino\n");
            break;
        }

        if((abs(punto->x - destino.x) == 1 &&
            punto->y == destino.y) ||
           (abs(punto->y - destino.y) == 1 &&
            punto->x == destino.x))
        {
            push(pila, crearCoordenada(destino.x, destino.y));
            printf("\nSe encontro el destino\n");
            break;
        }

        mov = movimientosPosibles(lab, *punto);


        if(mov.right)
        {
            punto = crearCoordenada(punto->x, punto->y + 1);
        }
        else if(mov.left)
        {
            punto = crearCoordenada(punto->x, punto->y - 1);
        }
        else if(mov.down)
        {
            punto = crearCoordenada(punto->x + 1, punto->y);
        }
        else if(mov.up)
        {
            punto = crearCoordenada(punto->x - 1, punto->y);
        }
        else
        {
            if(lab[punto->x][punto->y] != 'A')
                lab[punto->x][punto->y] = 'o';

            free(pop(pila));
            continue;
        }

        lab[punto->x][punto->y] = '.';
        push(pila, punto);
    }
    return pila;
}

void imprimirCamino(Pila *pila)
{
    if(pilaVacia(*pila))
        return;

    Coordenada *punto = (Coordenada*)pop(pila);

    imprimirCamino(pila);

    imprimirCoordenada(punto);
    printf("\n");

    push(pila, punto);
}