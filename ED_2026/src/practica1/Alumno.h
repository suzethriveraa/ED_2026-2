#ifndef ALUMNO_H
#define ALUMNO_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Lista.h"
//Estructura del alumno
typedef struct{
	unsigned int matricula;
	char nombre [64];
	int semestres;
	float promedio;
}Alumno;

void crearAlumno(Lista *lista);
void imprimirAlumno(void*);
int compararMatricula(void*,void*);
int compararNombre(void*,void*);
int compararSemestre(void*,void*);
int compararPromedio(void*,void*);
void reordenarAlumnos(Lista *lista);
void eliminarAlumno(Lista *lista);
void buscarAlumno(Lista lista);

#endif
