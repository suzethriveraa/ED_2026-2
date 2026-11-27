cflags = -Wall -Werror -std=c99 -O2

includes = -I . \
           -I ../datastructures/tablashash:cuadratica \
           -I ../datastructures/arbol \
           -I ../datastructures/nodo \
           -I ../datastructures/lista \
           -I ../iostring

source = Main.c Funciones.c Libro.c \
         ../datastructures/tablashash:cuadratica/HashQ.c \
         ../datastructures/arbol/ArbolLibro.c

output = ../../bin/practica8

build:
	gcc $(cflags) $(source) -o $(output) $(includes)
	@echo "Compilo Exitosamente!!!"

run:
	$(output)