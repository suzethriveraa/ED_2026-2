#include "Cancion.h"


Canciones cargarCanciones(void)
{
	static Cancion biblioteca[] = 
	{
		(Cancion){"St. Chroma","Tyler, The Creator",2024},
		(Cancion){"Like Him","Tyler, The Creator",2024},
		(Cancion){"Bound 2","Kanye West",2013},
		(Cancion){"Y,¿Si fuera ella?","Alejandro Sanz",1997},
		(Cancion){"Vivo si me exiges","Latin Mafia",2023},
		(Cancion){"mal comunicada","Akriila y Latin Mafia",2025},
		(Cancion){"Abrazame muy fuerte","Juan Gabriel",2000},
		(Cancion){"Himno del Mediocre","Ca7riel y Paco Amoroso",2026},
		(Cancion){"IFHY","Tyler, The Creator",2017},
		(Cancion){"Vienna","Billy Joel",1977},
		(Cancion){"New York State of Mind","Billy Joel",1976},
		(Cancion){"Man in the Mirror","Michael Jackson",2004},
		(Cancion){"New Magic Wand","Tyler, The Creator",2000},
		(Cancion){"neo roneo","Rusowsky y Latin Mafia",2025},
		(Cancion){"TELEKINESIS","Travis Scott",2023},
		(Cancion){"JPN","Alvaro Diaz",2024}
	};	
	static Canciones canciones;
	canciones.cancion = biblioteca;
	canciones.cant = sizeof(biblioteca)/sizeof(Cancion);
	return canciones;
}

void imprimirCanciones(Canciones canciones){
	printf("\n Canciones TOTAL:%zu",canciones.cant);
	for(int i = 0 ; i< canciones.cant; i++)
	{
		printf("\n[%d]",i);
		imprimirCancion(&canciones.cancion[i]);
	}
}

void imprimirCancion(void *dato){
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);
	printf("| %-20s ",cancion->autor);
	printf("| %hu\n\n ",cancion->release_date);
}
void imprimirNombre(void *dato){
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);	
}

void cambiarBucle(int *bucle){
	if(*bucle == 0){
    *bucle = 1;
    printf("\nBucle activado");
    }
    else{
    *bucle = 0;
    printf("\nBucle desactivado");
    }
}
void cancionAnterior(ListaD lista, Nodod **actual, int bucle){
	if(*actual == NULL){
		printf("\nNo hay ninguna cancion en reproduccion");
    return;
    }
	if((*actual)->ant != NULL){
    *actual = (*actual)->ant;
    }
    else if (bucle){
		*actual = lista.fin;
    }
    else{
        printf("\nYa estas en la primera cancion");
        return;
    }
		printf("\nCancion actual: ");
		imprimirCancion((*actual)->dato);
		printf("\n\n");
}
void cancionSiguiente(ListaD lista, Nodod  **actual, int bucle){
	if(*actual == NULL){
        printf("\nNo hay ninguna cancion en reproduccion");
        return;
	}
    if((*actual)->sig != NULL){
        *actual = (*actual)->sig;
    }
    else if(bucle){
        *actual = lista.inicio;
    }
    else{
        printf("\nYa estas en la ultima cancion");
        return;
    }

    printf("\nCancion actual: ");
    imprimirCancion((*actual)->dato);
}
void agregarCancion(ListaD *lista, Nodod **actual, Canciones canciones){
	int seleccion;
    int posicion;
    imprimirCanciones(canciones);
    printf("\nEscoge una cancion: ");
    scanf("%d", &seleccion);
	//validacioin por si  se selecciona una cancion que no esta en la lista
    if (seleccion < 0 || seleccion >= (int)canciones.cant){
		printf("\nCancion no encontrada. Selecciona otra\n");
		return;
    }
    printf("\nCancion seleccionada: ");
    imprimirCancion(&canciones.cancion[seleccion]);
    // Mostrar lista actual
    printf("\nLista de reproduccion actual:\n");
    imprimirListaD(*lista, imprimirNombre);
    // Elegir posicion
    printf("\n\nPosicion para agregar (0 a %zu): ", lista->cant);
    scanf("%d", &posicion);
    if (posicion < 0 || posicion >(int)lista->cant){
		printf("\nPosicion no valida\n");
    }
	insertarPosicionD(lista,&canciones.cancion[seleccion],posicion);
    // Si es la primera cancion agregada
    if (*actual == NULL){
        *actual = lista->inicio;
	}
	printf("\nCancion agregada");
}
void mostrarListaReproduccion(ListaD lista){
	printf("\nLISTA DE REPRODUCCION:\n");
    imprimirListaD(lista, imprimirCancion);
}
void quitarCancion(ListaD *lista, Nodod **actual){
	int posicion;
    if (!lista->inicio){
		printf("\nLista de reproduccion vacia\n");
		return;
		}
	printf("\nCANCIONES DE LA LISTA:\n");
    Nodod *aux = lista->inicio;
    int i = 0;
    while (aux){
		printf("[%d] ", i);
        imprimirNombre(aux->dato);
        printf("\n");
        aux = aux->sig;
        i++;
       }
    printf("\nEscoge la cancion que quieres eliminar: ");
    scanf("%d", &posicion);
    //clear_buffer();
    if (posicion < 0 || posicion >= (int)lista->cant){
        printf("\nPosicion no valida\n");
        return;
    }
    aux = lista->inicio;
    for (int i = 0; i < posicion; i++){
        aux = aux->sig;
    }
    // Si se elimina la cancion actual
    if (aux == *actual){
        *actual = aux->sig;
    if (*actual == NULL){
        *actual = aux->ant;
      }
    }
    eliminarPosicionD(lista, posicion);
    if (lista->cant == 0){
        *actual = NULL;
    }
	printf("\nCancion eliminada\n");
  }
 void reiniciarReproduccion(ListaD lista, Nodod **actual){
	 if (!lista.inicio){
         printf("\nLista de reproduccion vacia\n");
     }
     else{
         *actual = lista.inicio;
         printf("\nReproduccion reiniciada\n");
         printf("\nCancion actual:\n");
         imprimirCancion((*actual)->dato);
    }
 }
void mostrarReproduccion(ListaD lista, Nodod *actual, int bucle)
{
    if (actual == NULL)
    {
        printf("\nNinguna <<-- Ninguna -->> Ninguna\n");
        return;
    }

    // ANTERIOR
    if (actual->ant != NULL)
    {
        imprimirNombre(actual->ant->dato);
    }
    else if (bucle)
    {
        imprimirNombre(lista.fin->dato);
    }
    else
    {
        printf(" Ninguna ");
    }

    printf(" <<-- ");

    // ACTUAL
    imprimirNombre(actual->dato);

    printf(" -->> ");

    // SIGUIENTE
    if (actual->sig != NULL)
    {
        imprimirNombre(actual->sig->dato);
    }
    else if (bucle)
    {
        imprimirNombre(lista.inicio->dato);
    }
    else
    {
        printf(" Ninguna ");
    }

    printf("\n");
}
