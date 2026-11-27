cflags = -Wall -Werror -std=c99 -O2

includes = -I ../iostring \
           -I ../datastructures/nodo \
           -I ../datastructures/lista

libs = ../../lib -liostring -lLista

source = $(wildcard *.c) ../datastructures/lista/Pila.o

output = ../../bin/practica4

build:
	gcc $(cflags) $(source) -o $(output) $(includes) -L $(libs)
	@echo "Compilo Exitosamente!!!"

run:
	$(output)