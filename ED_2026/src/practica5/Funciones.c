#include <stdio.h>
#include <stdlib.h>
#include <Pila.h>
#include <Nodo.h>
#include "Funciones.h"
#include <math.h>

void insertarArbol(Arbol *arbol, int numero){
	if(arbol->raiz==NULL){
	arbol->raiz = crearNodoa(numero);
	}
	else{
	Nodoa *aux = arbol->raiz;
	while(aux!=NULL){
		if(numero < aux->dato){
			if(aux->izq ==NULL){
			aux->izq = crearNodoa(numero);
			if(aux->izq!=NULL){
			aux->izq->padre = aux;
				}
				break;
			}
			else{
			aux= aux->izq;
			}
		}
			else if(numero > aux->dato){
			if(aux->der == NULL){
			aux->der = crearNodoa(numero);
			if(aux->der!=NULL){
				aux->der->padre=aux;
					}
				break;
			}
			else{
				aux = aux->der;
				}
			}
		else{
		if(numero == aux->dato){
		printf("\nEl numero ya existe en esa posicion");
			break;
					}
				}
			}
		}
	}

	//funcion mostrar arbol


void mostrarArbol(Arbol *arbol){
    if(arbol->raiz == NULL){
        printf("\nNo hay un arbol. Ingresa uno :)");
        return;
    }

    Nodoa *aux = arbol->raiz;
    Pila pila = inicializarPila(-1);
    push(&pila, aux);

    while(!pilaVacia(pila)){
        int nivel = 0;

        aux = pop(&pila);

        if(aux->izq != NULL){
            push(&pila, aux->izq);
        }

        if(aux->der != NULL){
            push(&pila, aux->der);
        }

        Nodoa *actual = aux;

        while(actual->padre != NULL){
            actual = actual->padre;
            nivel++;
        }

        printf("\n");

        for(int i = 0; i < nivel - 1; i++){
            actual = aux;

            for(int j = 0; j < nivel - i - 1; j++){
                actual = actual->padre;
            }

            if(actual == actual->padre->der &&
               actual->padre->izq != NULL){
                printf(" |      ");
            }
            else{
                printf("        ");
            }
        }

        if(aux->padre != NULL){
            if(aux == aux->padre->izq){
                printf(" |____L ");
            }
            else{
                printf(" |____R ");
            }
        }

        printf("%d", aux->dato);
    }

    printf("\n");
}


	//eliminar dato de arbol
	void eliminarDatoA(Arbol *arbol,int numero){
		if(arbol->raiz == NULL){
			printf("\nEl arbol no existe. Esta vacio");
			return;
		}
		Nodoa *aux = arbol->raiz;
		while(aux!=NULL){
			if(aux->dato == numero){
				break;
			}
			if(numero < aux->dato){
				//vamos a la izquierda
				aux = aux->izq;
			}
			else if(numero > aux->dato){
				//vamos a la derecha
				aux = aux ->der;
			}
		}
		if(aux==NULL){
			printf("\nEl numero no esta en el arbol");
			return;
		}
		if(aux->izq == NULL && aux->der ==NULL){
			if(aux == arbol->raiz){
				arbol->raiz = NULL;
				free(aux);
				return;
			}
			if(aux == aux->padre->izq){
				aux->padre->izq = NULL;
			}
			if(aux == aux->padre->der){
				aux->padre->der = NULL;
			}
		free(aux);
		return;
		}
		if(aux->izq!=NULL){
			if(aux->der==NULL){
				Nodoa *ayuda = aux->izq;
				//apuntador ayuda nos servirá para identificar al hijo izquierdo
				if(aux == arbol->raiz){
					arbol->raiz = ayuda;
				}
				
				else if(aux == aux->padre->izq){
					aux->padre->izq = ayuda;
					}
					else {
						aux->padre->der = ayuda;
					}
					ayuda -> padre = aux->padre;
					free(aux);
					return;
				}
			}
		if(aux->der!=NULL){
			if(aux->izq==NULL){
				Nodoa *ayuda = aux->der;
				if(aux==arbol->raiz){
					arbol->raiz = ayuda;
				}
								
				else if(aux == aux->padre->izq){
					aux->padre->izq = ayuda;
					}
					else {
						aux->padre->der = ayuda;
					}
					ayuda -> padre = aux->padre;
					free(aux);
					return;
		}
		}
		if(aux->izq != NULL && aux->der != NULL){
		Nodoa *ayuda = aux->der;
		while(ayuda->izq != NULL){
        ayuda = ayuda->izq;
		}

		aux->dato = ayuda->dato;

		Nodoa *hijo = ayuda->der;

		if(ayuda == ayuda->padre->izq){
        ayuda->padre->izq = hijo;
    }
		else{
			ayuda->padre->der = hijo;
    }

    if(hijo != NULL){
        hijo->padre = ayuda->padre;
    }

    free(ayuda);
    return;
}
		
	//llave que cierra arriba
	}
	//equilibrar arbol
	void equilibrarArbol(Arbol *arbol){
		if(arbol->raiz == NULL){
			printf("\nNo existe arbol. Ingresa uno antes :)");
			return;
		}
		Pila pila = inicializarPila(-1);
		Nodoa *aux = arbol->raiz;
		//numeros guardara los numeros del arbol 
		// i nos indicara en que posicion
		int numeros [20];
		int i = 0;
		
		while(aux!=NULL || !pilaVacia(pila)){
			while(aux!=NULL){
				push(&pila,aux);
				aux = aux->izq;
			}
			aux = pop(&pila);
			//recorrido
			if(i>=20){
				printf("\nEl arbol supera el limite de numeros");
				return;
			}
			numeros[i] = aux->dato;
			i++;
			aux = aux -> der;
		}
			//tenemos que tener medio entonces seria
			int medio = i/2;
			//esto mantendra el arbol en equilibrio cuando lo partamos
			Arbol nuevo;
			nuevo.raiz = NULL;
			int inicio[20], fin[20];	
			int cima = 0;

			inicio[cima] = 0;
			fin[cima] = i - 1;
			cima++;

			while(cima > 0){
				cima--;

			int izq = inicio[cima];
			int der = fin[cima];

				if(izq > der){
				continue;
				}

		medio = (izq + der + 1) / 2;
		insertarArbol(&nuevo, numeros[medio]);

		// Guardar primero la mitad derecha
	// Guardar primero la mitad derecha
		if(medio < der){
		inicio[cima] = medio + 1;
		fin[cima] = der;
		cima++;
}

// Guardar después la mitad izquierda
if(izq < medio){
    inicio[cima] = izq;
    fin[cima] = medio - 1;
    cima++;
}
	}
			
		Pila pendientes = inicializarPila(-1);
		push(&pendientes, arbol->raiz);

		while(!pilaVacia(pendientes)){
		aux = pop(&pendientes);

		if(aux->izq != NULL){
        push(&pendientes, aux->izq);
		}
		if(aux->der != NULL){
        push(&pendientes, aux->der);
    }

		free(aux);
}

		arbol->raiz = nuevo.raiz;
		printf("\nSe equilbro el arbol");
	}
	//funcion liberar arbol
void liberarArbol(Arbol *arbol)
{
    if(arbol->raiz == NULL)
    {
        printf("\nEl arbol ya esta vacio");
        return;
    }

    Pila pila = inicializarPila(-1);
    Pila ayuda = inicializarPila(-1);

    push(&pila, arbol->raiz);

    while(!pilaVacia(pila))
    {
        Nodoa *aux = pop(&pila);

        push(&ayuda, aux);

        if(aux->izq != NULL)
        {
            push(&pila, aux->izq);
        }

        if(aux->der != NULL)
        {
            push(&pila, aux->der);
        }
    }

    while(!pilaVacia(ayuda))
    {
        Nodoa *aux = pop(&ayuda);
        free(aux);
    }

    arbol->raiz = NULL;
    printf("\nSe libero el arbol");
}

int convertirPostfix(char expresion[], char postfix[]){
    Pila pila = inicializarPila(-1);
    char operadores[200];

    int i = 0;
    int j = 0;
    int k = 0;
    int espera = 1;
    int valido = 1;

    while(expresion[i] != '\0'){
        char dato = expresion[i];

        if(dato == ' '){
            i++;
            continue;
        }

        if((dato >= 'a' && dato <= 'z') ||
           (dato >= 'A' && dato <= 'Z')){

            if(espera == 0){
                valido = 0;
                break;
            }

            postfix[j] = dato;
            j++;
            espera = 0;
        }
        else if(dato == '('){
            if(espera == 0){
                valido = 0;
                break;
            }

            operadores[k] = dato;
            push(&pila, &operadores[k]);
            k++;
        }
        else if(dato == ')'){
            if(espera == 1){
                valido = 0;
                break;
            }

            int encontro = 0;

            while(!pilaVacia(pila)){
                char aux = *(char*)pop(&pila);

                if(aux == '('){
                    encontro = 1;
                    break;
                }

                postfix[j] = aux;
                j++;
            }

            if(encontro == 0){
                valido = 0;
                break;
            }

            espera = 0;
        }
        else if(dato == '+' || dato == '-' ||
                dato == '*' || dato == '/' ||
                dato == '^'){

            if(espera == 1){
                valido = 0;
                break;
            }

            int prioridad = 0;

            if(dato == '+' || dato == '-'){
                prioridad = 1;
            }
            else if(dato == '*' || dato == '/'){
                prioridad = 2;
            }
            else{
                prioridad = 3;
            }

            while(!pilaVacia(pila)){
                char aux = *(char*)peek(pila);
                int nivel = 0;

                if(aux == '('){
                    break;
                }

                if(aux == '+' || aux == '-'){
                    nivel = 1;
                }
                else if(aux == '*' || aux == '/'){
                    nivel = 2;
                }
                else{
                    nivel = 3;
                }

                if(nivel < prioridad){
                    break;
                }

                if(dato == '^' && aux == '^'){
                    break;
                }

                postfix[j] = *(char*)pop(&pila);
                j++;
            }

            operadores[k] = dato;
            push(&pila, &operadores[k]);
            k++;

            espera = 1;
        }
        else{
            valido = 0;
            break;
        }

        i++;
    }

    if(espera == 1){
        valido = 0;
    }

    if(valido == 1){
        while(!pilaVacia(pila)){
            char aux = *(char*)pop(&pila);

            if(aux == '('){
                valido = 0;
                break;
            }

            postfix[j] = aux;
            j++;
        }
    }

    while(!pilaVacia(pila)){
        pop(&pila);
    }

    postfix[j] = '\0';

    return valido;
}

	
	