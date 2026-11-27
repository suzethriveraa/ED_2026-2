cflags = -Wall -Werror -std=c99 -O2

includes = -I ../iostring \
           -I ../datastructures/nodo \
           -I ../datastructures/lista \
           -I ../datastructures/arbol \
           -I ../datastructures/heap

libs = ../../lib -liostring -lLista

source = $(wildcard *.c) \
         ../datastructures/arbol/ArbolHeap.c \
         ../datastructures/nodo/Nodo.o \
         ../datastructures/heap/heap.c \
         ../datastructures/lista/Pila.o

output = ../../bin/practica7

build:
	gcc $(cflags) $(source) -o $(output) $(includes) -L $(libs)
	@echo "Compilo Exitosamente!!!"

run:
	$(output)