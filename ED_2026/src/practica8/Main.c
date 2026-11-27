#include <stdio.h>
#include "Funciones.h"
int main(void)
{
    Biblioteca biblioteca;
    if(!iniciarBiblioteca(&biblioteca))
    {
        printf("No se pudo inicializar la biblioteca.\n");
        liberarBiblioteca(&biblioteca);
        return 1;
    }
    int opcion=-1;
    do
    {
        printf("\n");
        printf("1. Buscar por ISBN\n");
        printf("2. Buscar por titulo\n");
        printf("3. Buscar por autor\n");
        printf("4. Buscar por anio\n");
        printf("5. Eliminar libro\n");
        printf("6. Terminar programa\n");
        int estado=leerNumero("Que opcion deseas realizar: ",&opcion);
        if(estado==0)
        {
            break;
        }
        if(estado<0)
        {
            continue;
        }
        switch(opcion)
        {
            case 1:
                buscarPorISBN(&biblioteca);
                break;
            case 2:
                buscarPorTitulo(&biblioteca);
                break;
            case 3:
                buscarPorAutor(&biblioteca);
                break;
            case 4:
                buscarAnios(&biblioteca);
                break;
            case 5:
                eliminarPorISBN(&biblioteca);
                break;
            case 6:
                printf("\nFin del programa\n");
                break;
            default:
                printf("Opcion incorrecta\n");
                break;
        }
    }
    while(opcion!=6);
    liberarBiblioteca(&biblioteca);
    return 0;
}
