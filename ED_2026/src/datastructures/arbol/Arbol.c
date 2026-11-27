#include <math.h>
#include <stdio.h>
#include "Arbol.h"
#include "Pila.h"
#include "Funciones.h"


size_t altura(Arbol arbol)
{
	Arbol arbol_izq,arbol_dch;
	size_t hd,hi;
	if(!arbol.raiz) 
		return 0;
	if(!arbol.raiz->izq && !arbol.raiz->der)
		return 1;
	arbol_izq.raiz = arbol.raiz->izq;
	arbol_dch.raiz = arbol.raiz->der;
	hi = altura(arbol_izq);
	hd = altura(arbol_dch);
	if( hi>hd )
		return hi + 1;
	else
		return hd + 1;
}




size_t alturaI(Arbol arbol)
{
	size_t max_altura = 0;
	
	if (!arbol.raiz)
		return max_altura;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			//SE RECORREN LOS HIJOS IZQUIERDOS
			// Apilar nodo padre antes del bajar
			push(&pila, actual);
			
			// Actualizar la altura máxima según la profundidad de la pila
			if (pila.cant > max_altura)
				max_altura = pila.cant;
			
			actual = actual->izq;
		}
		else
		{
			//Se consulta el padre
			Nodoa *padre = peek(pila);
			
			// Si existe hijo derecho y aún no lo hemos visitado, recorrer
			if (padre->der != NULL && ultimo_visitado != padre->der)
			{
				actual = padre->der;
			}
			else
			{
				// Remover si ya se recorrieron los hijos
				ultimo_visitado = pop(&pila);
			}
		}
	}

	return max_altura;
}


void preordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			printf(" ");
			imprimir((void *)(long)actual->dato);
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);			
			if (padre->der != NULL && ultimo_visitado != padre->der)
				actual = padre->der;
			else
				ultimo_visitado = pop(&pila);
		}
	}
}


void ordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = pop(&pila);			
			printf(" ");
			imprimir((void *)(long)padre->dato);
			if (padre->der != NULL && ultimo_visitado != padre->der)
				actual = padre->der;
			else
				ultimo_visitado = padre;
		}
	}
}



void postordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);			
			if (padre->der != NULL && ultimo_visitado != padre->der)
				actual = padre->der;
			else
			{
				printf(" ");
				imprimir((void *)(long)padre->dato);
				ultimo_visitado = pop(&pila);
			}
		}
	}
}


void preorden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	printf(" ");
	imprimir((void *)(long)raiz->dato);
	preorden(raiz->izq,imprimir);
	preorden(raiz->der,imprimir);
}

void orden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	orden(raiz->izq,imprimir);
	printf(" ");
	imprimir((void *)(long)raiz->dato);
	orden(raiz->der,imprimir);	
}


void inverso(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	inverso(raiz->der,imprimir);	
	printf(" ");
	imprimir((void *)(long)raiz->dato);
	inverso(raiz->izq,imprimir);
}

void postorden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	postorden(raiz->izq,imprimir);
	postorden(raiz->der,imprimir);
	printf(" ");
	imprimir((void *)(long)raiz->dato);	
}


void imprimirOrden(Arbol arbol,fn_imprimir imprimir,int opcion)
{
	switch(opcion)
	{
		case PREORDEN: 
			//preorden(arbol.raiz,imprimir);
			preordenI(arbol,imprimir);
			break;
		case ORDEN: 
			//orden(arbol.raiz,imprimir);
			ordenI(arbol,imprimir);
			break;
		case INVERSO: 
			inverso(arbol.raiz,imprimir);
			break;
		case POSTORDEN: 
			//postorden(arbol.raiz,imprimir);			
			postordenI(arbol,imprimir);
			break;
	}
}




void imprimir_arbol(Nodoa* nodo, int nivel,fn_imprimir imprimir)
{
    int i;
    if (nodo != NULL)
    {
        printf(" ");
		imprimir((void *)(long)nodo->dato);
        if(nodo->der)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____R ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->der, nivel + 1,imprimir);
        }
        if(nodo->izq)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                printf(" |      ");
                //printf(" |      ");
            }
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____L ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->izq, nivel + 1,imprimir);
        }
    }
}

void imprimirArbol(Arbol arbol,fn_imprimir imprimir)
{
	imprimir_arbol(arbol.raiz,0,imprimir);
}

void crearArbolExpresion(Arbol *arbol, char postfix[]){
    Pila pila = inicializarPila(-1);
    int i = 0;

    while(postfix[i] != '\0'){
        Nodoa *nuevo = crearNodoa(postfix[i]);

        if(nuevo == NULL){
            while(!pilaVacia(pila)){
                Arbol ayuda;
                ayuda.raiz = pop(&pila);
                liberarArbol(&ayuda);
            }

            arbol->raiz = NULL;
            return;
        }

        if(postfix[i] == '+' || postfix[i] == '-' ||
           postfix[i] == '*' || postfix[i] == '/' ||
           postfix[i] == '^'){

            nuevo->der = pop(&pila);
            nuevo->izq = pop(&pila);

            if(nuevo->izq != NULL){
                nuevo->izq->padre = nuevo;
            }

            if(nuevo->der != NULL){
                nuevo->der->padre = nuevo;
            }
        }

        push(&pila, nuevo);
        i++;
    }

    arbol->raiz = pop(&pila);
}
void imprimirLetra(void *dato){
    printf("%c", (char)(long)dato);
}

void evaluarExpresion(Arbol *arbol){
    if(arbol->raiz == NULL){
        printf("\nNo hay arbol");
        return;
    }

    Pila pila = inicializarPila(-1);
    Pila ayuda = inicializarPila(-1);

    Nodoa *nodos[200];
    double resultados[200];
    double valores[256] = {0};
    int usados[256] = {0};

    int cantidad = 0;
    int error = 0;

    push(&pila, arbol->raiz);

    while(!pilaVacia(pila)){
        Nodoa *aux = pop(&pila);

        push(&ayuda, aux);

        if(aux->izq != NULL){
            push(&pila, aux->izq);
        }

        if(aux->der != NULL){
            push(&pila, aux->der);
        }
    }

    while(!pilaVacia(ayuda)){
        nodos[cantidad] = pop(&ayuda);
        cantidad++;
    }

    for(int i = 0; i < cantidad; i++){
        Nodoa *aux = nodos[i];
        char dato = aux->dato;

        if((dato >= 'a' && dato <= 'z') ||
           (dato >= 'A' && dato <= 'Z')){

            if(usados[(unsigned char)dato] == 0){
                printf("\nIngresa el valor de %c: ", dato);

                if(scanf("%lf", &valores[(unsigned char)dato]) != 1){
                    error = 1;
                    break;
                }

                usados[(unsigned char)dato] = 1;
            }

            resultados[i] = valores[(unsigned char)dato];
        }
        else{
            double izq = 0;
            double der = 0;

            for(int j = 0; j < i; j++){
                if(nodos[j] == aux->izq){
                    izq = resultados[j];
                }

                if(nodos[j] == aux->der){
                    der = resultados[j];
                }
            }

            if(dato == '+'){
                resultados[i] = izq + der;
            }
            else if(dato == '-'){
                resultados[i] = izq - der;
            }
            else if(dato == '*'){
                resultados[i] = izq * der;
            }
            else if(dato == '/'){
                if(der == 0){
                    printf("\nNo se puede dividir entre cero");
                    error = 1;
                    break;
                }

                resultados[i] = izq / der;
            }
            else if(dato == '^'){
                resultados[i] = pow(izq, der);
            }

            if(!isfinite(resultados[i])){
                error = 1;
                break;
            }
        }
    }

    if(error == 0){
        printf("\nResultado = %.10g\n",
               resultados[cantidad - 1]);
    }
    else{
        printf("\nNo se pudo evaluar la expresion");
    }
}

void mostrarExpresion(Arbol *arbol){
    if(arbol->raiz == NULL){
        printf("\nNo existe un arbol");
        return;
    }

    Pila pila = inicializarPila(-1);
    Nodoa *aux = arbol->raiz;

    push(&pila, aux);

    while(!pilaVacia(pila)){
        aux = pop(&pila);

        int nivel = 0;
        Nodoa *ayuda = aux;

        while(ayuda->padre != NULL){
            nivel++;
            ayuda = ayuda->padre;
        }

        printf("\n");

        for(int i = 0; i < nivel; i++){
            printf("    ");
        }

        if(aux->padre != NULL){
            if(aux == aux->padre->izq){
                printf("|___L ");
            }
            else{
                printf("|___R ");
            }
        }

        printf("%c", aux->dato);

        if(aux->der != NULL){
            push(&pila, aux->der);
        }

        if(aux->izq != NULL){
            push(&pila, aux->izq);
        }
    }

    printf("\n");
}
