cflags = -Wall -Werror -std=c99 -O2

includes = -I ../iostring \
           -I ../datastructures/nodo \
           -I ../datastructures/lista \
           -I ../datastructures/arbol

libs = ../../lib -liostring -lLista

source = $(wildcard *.c) \
         ../datastructures/lista/Pila.o \
         ../datastructures/nodo/Nodo.o

output = ../../bin/practica5

build:
	gcc $(cflags) $(source) -o $(output) $(includes) -L $(libs)
	@echo "Compilo Exitosamente!!!"

run:
	$(output)