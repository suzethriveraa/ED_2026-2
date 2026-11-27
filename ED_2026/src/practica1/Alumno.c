#include "Alumno.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Lista.h"
#include "Nodo.h"
void crearAlumno(Lista *lista)
{
    Alumno *nuevo = calloc(1, sizeof(Alumno));
    if(!nuevo)
        return;
    Alumno encontrado = {0};
    printf("\nCaptura matricula: ");
    scanf("%u", &encontrado.matricula);

    if(buscarDato(*lista, &encontrado, compararMatricula)){
        printf("\nLa matricula ya existe. Ingresa otra.");
        free(nuevo);
        return;
    }

    nuevo->matricula = encontrado.matricula;

    printf("\nCaptura nombre: ");
    scanf("%63s", nuevo->nombre);

    printf("\nCaptura semestre: ");
    scanf("%d", &nuevo->semestres);

    printf("\nCaptura promedio: ");
    scanf("%f", &nuevo->promedio);

    insertarOrdenado(lista, nuevo);
}

void imprimirAlumno(void *a){
	Alumno *alumno = (Alumno*)a;
	printf("\n Matricula: %u | Nombre: %s | Semestre: %d | Promedio: %.2f", alumno->matricula,alumno->nombre,alumno->semestres,alumno->promedio); //imprime matricula
}

int compararMatricula(void *a,void *a2){
	Alumno *alumno1= (Alumno *)a;
	Alumno *alumno2= (Alumno *)a2;
	//comparaciones 
	//comparacion si es menor a que b 
	if(alumno1->matricula<alumno2->matricula){
		return -1;
	}
	//comparacion si a es mayor que b
	else if(alumno1->matricula>alumno2->matricula){
		return 1;
	}
	//si son iguales 0
	return 0;
}

int compararNombre(void*a,void*a2){
	Alumno *alumno1= (Alumno *)a;
	Alumno *alumno2= (Alumno *)a2;
	//comparar strcmp 
	return strcmp(alumno1->nombre, alumno2->nombre);
}

int compararSemestre(void *a, void *a2){
	Alumno *alumno1= (Alumno *)a;
	Alumno *alumno2= (Alumno *)a2;
	//comparaciin
	//menor semestre a que b
	if(alumno1->semestres<alumno2->semestres){
		return -1;
	}
	//mayor semestre a que b
	else if(alumno1->semestres>alumno2->semestres){
		return 1;
	}
	//si son iguales 
	return 0;
}

int compararPromedio(void *a, void *a2){
	Alumno *alumno1= (Alumno *)a;
	Alumno *alumno2= (Alumno *)a2;
	//omparacions
	//si el promedio de alumno A es menor al del alumno B
	if(alumno1->promedio < alumno2->promedio){
		return -1;
	}
	else if(alumno1->promedio > alumno2->promedio){
		return 1;
	}
	//si son iguales
	return 0;
}
void reordenarAlumnos(Lista *lista){
		int opcionOrdenar;
		int ordenOrdenar;
		Orden ordenElegido;
		printf("\nSeleccione la opcion para ordenar: ");
		printf("\n1.Matricula\n2.Nombre\n3.Semestre\n4.Promedio");
		scanf("%d",&opcionOrdenar);
		printf("\nQue orden?\n1.Ascendente\n2.Descendente");
		scanf("%d",&ordenOrdenar);
		if(ordenOrdenar == 1){
			ordenElegido = ASCENDENTE;
		}
		else{
			ordenElegido = DESCENDENTE;
		}
		switch(opcionOrdenar){
			case 1:
			ordenarLista(lista, compararMatricula, ordenElegido);
			break;
			case 2: 
			ordenarLista(lista, compararNombre, ordenElegido);
			break;
			case 3: 
			ordenarLista(lista,compararSemestre,ordenElegido);
			break;
			case 4:
			ordenarLista(lista, compararPromedio, ordenElegido);
			break;
		}
}

void buscarAlumno(Lista lista){
	int opcionBuscar;
	Alumno encontrado = {0};
	Nodo *aux = lista.inicio;
	printf("\nBuscar alumno por:\n1.Matricula\n2.Nombre\n3.Semestre\n4.Promedio");
	scanf("%d",&opcionBuscar);
	switch(opcionBuscar){
		case 1: 
		printf("\nMatricula: ");
		scanf("%u",&encontrado.matricula);
		while(aux){
			if(compararMatricula(&encontrado,aux->dato)==0){
				imprimirAlumno(aux->dato);
				return;
			}
			aux = aux->sig;
		}
		break;
		case 2: 
		printf("\nNombre: ");
		scanf("%63s",encontrado.nombre);
		while(aux){
			if(compararNombre(&encontrado,aux->dato)==0){
				imprimirAlumno(aux->dato);
				return;
			}
			aux = aux->sig;
		}
			break;
			case 3: 
			printf("\nSemestre: ");
			scanf("%d",&encontrado.semestres);
			while(aux){
				if(compararSemestre(&encontrado,aux->dato)==0){
					imprimirAlumno(aux->dato);
					return;
				}
				aux = aux->sig;
			}
			break;
			case 4: 
			printf("\nPromedio: ");
			scanf("%f",&encontrado.promedio);
			while(aux){
				if(compararPromedio(&encontrado,aux->dato)==0){
					imprimirAlumno(aux->dato);
					return;
				}
				aux = aux->sig;
			}
			break;
			default: 
			printf("\nOpcion no valida,intente de nuevo:c");
			return;
			
		}
		printf("\nAlumno no encontrado :c");
	}
	
	void eliminarAlumno(Lista *lista){
		Alumno eliminar = {0};
		printf("\nIngresa la matricula del alumno que quieras eliminar: ");
		scanf("%u",&eliminar.matricula);
		eliminarDato(lista,&eliminar,compararMatricula);
	}

