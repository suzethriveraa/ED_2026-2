cflags = -Wall -Werror -std=c99 -O2

includes = -I . \
           -I ../iostring \
           -I ../datastructures/nodo \
           -I ../datastructures/lista \
           -I ../datastructures/arbol

libs = ../../lib -liostring -lLista -lm

source = Main.c Funciones.c \
         ../datastructures/lista/Pila.o \
         ../datastructures/nodo/Nodo.o \
         ../datastructures/arbol/Arbol.c

output = ../../bin/practica6

build:
	gcc $(cflags) $(source) -o $(output) $(includes) -L $(libs)
	@echo "Compilo Exitosamente!!!"

run:
	$(output)