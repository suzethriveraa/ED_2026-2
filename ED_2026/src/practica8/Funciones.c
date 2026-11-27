#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include "Funciones.h"
int compararCadena(const char *a,const char *b)
{
    while(*a && *b)
    {
        unsigned char ca=(unsigned char)tolower((unsigned char)*a);
        unsigned char cb=(unsigned char)tolower((unsigned char)*b);
        if(ca!=cb)
        {
            return ca<cb?-1:1;
        }
        a++;
        b++;
    }
    return (*a!=0)-(*b!=0);
}
int signo(int x)
{
    return (x>0)-(x<0);
}
int comparaISBN(void *a,void *b)
{
    return signo(compararCadena(((Libro*)a)->isbn,((Libro*)b)->isbn));
}
int comparaTitulo(void *a,void *b)
{
    return signo(compararCadena(((Libro*)a)->titulo,((Libro*)b)->titulo));
}
int comparaAutor(void *a,void *b)
{
    return signo(compararCadena(((Libro*)a)->autor,((Libro*)b)->autor));
}
int comparaAnio(void *a,void *b)
{
    return signo(((Libro*)a)->fecha-((Libro*)b)->fecha);
}
int inicial(const char *texto)
{
    while(*texto && isspace((unsigned char)*texto))
    {
        texto++;
    }
    return toupper((unsigned char)*texto);
}
int comparaInicialTitulo(void *a,void *b)
{
    return signo(inicial(((Libro*)a)->titulo)-inicial(((Libro*)b)->titulo));
}
int comparaInicialAutor(void *a,void *b)
{
    return signo(inicial(((Libro*)a)->autor)-inicial(((Libro*)b)->autor));
}

int foldingCadena(const char *texto)
{
    unsigned long long suma=0,grupo=0,sector=1;
    int cuenta=0;
    while(*texto)
    {
        grupo+=(unsigned char)tolower((unsigned char)*texto++);
        cuenta++;
        if(cuenta==3)
        {
            suma+=grupo*sector;
            grupo=0;
            sector++;
            cuenta=0;
        }
    }
    suma+=grupo*sector;
    return (int)(suma%INT_MAX);
}

int foldingISBN(void *dato)
{
    const char *s=((Libro*)dato)->isbn;
    unsigned long long suma=0,grupo=0,peso=1;
    int cuenta=0;
    while(*s)
    {
        if(isdigit((unsigned char)*s))
        {
            grupo=grupo*10+(*s-'0');
            cuenta++;
            if(cuenta==3)
            {
                suma+=grupo*peso;
                grupo=0;
                cuenta=0;
                peso++;
            }
        }
        s++;
    }
    return (int)((suma+grupo*peso)%INT_MAX);
}
int foldingTitulo(void *dato)
{
    return foldingCadena(((Libro*)dato)->titulo);
}
int foldingAutor(void *dato)
{
    return foldingCadena(((Libro*)dato)->autor);
}
int foldingAnio(void *dato)
{
    return ((Libro*)dato)->fecha;
}
int foldingInicialTitulo(void *dato)
{
    return inicial(((Libro*)dato)->titulo);
}
int foldingInicialAutor(void *dato)
{
    return inicial(((Libro*)dato)->autor);
}
int ordenTitulo(const Libro *a,const Libro *b)
{
    int c=compararCadena(a->titulo,b->titulo);
    if(c)
    {
        return c;
    }
    return compararCadena(a->isbn,b->isbn);
}
int ordenAnio(const Libro *a,const Libro *b)
{
    if(a->fecha!=b->fecha)
    {
        return a->fecha<b->fecha?-1:1;
    }
    return ordenTitulo(a,b);
}
int ordenAutor(const Libro *a,const Libro *b)
{
    int c=compararCadena(a->autor,b->autor);
    if(c)
    {
        return c;
    }
    return ordenTitulo(a,b);
}
int iniciarBiblioteca(Biblioteca *b)
{
    memset(b,0,sizeof(*b));
    b->acervo=obtener_libros();
    fn_folding folding[TOTAL_TABLAS] =
    {
        foldingISBN, foldingTitulo, foldingAutor,
        foldingAnio, foldingInicialTitulo, foldingInicialAutor
    };
    fn_comparar comparar[TOTAL_TABLAS] =
    {
        comparaISBN, comparaTitulo, comparaAutor,
        comparaAnio, comparaInicialTitulo, comparaInicialAutor
    };

    for(int i=0;i<TOTAL_TABLAS;i++)
    {
        if(!inicializarHashQ(&b->tablas[i],89,folding[i],comparar[i]))
        {
            return 0;
        }
    }
    for(size_t i=0;i<b->acervo.cantidad;i++)
    {
        Libro *libro=&b->acervo.libros[i];
        for(int t=0;t<TOTAL_TABLAS;t++)
        {
            if(!fn_insertKey(&b->tablas[t],libro))
            {
                return 0;
            }
        }
    }
    return 1;
}
void liberarBiblioteca(Biblioteca *b)
{
    for(int i=0;i<TOTAL_TABLAS;i++)
    {
        liberarHashQ(&b->tablas[i]);
    }

}
int leerLinea(const char *mensaje,char *destino,size_t limite)
{
    printf("%s",mensaje);
    if(!fgets(destino,(int)limite,stdin))
    {
        return 0;
    }
    char *salto=strchr(destino,'\n');
    if(salto)
    {
        *salto='\0';
    }
    else
    {
        int ch;
        while((ch=getchar())!='\n' && ch!=EOF)
        {
        }
    }
    return 1;
}
int leerNumero(const char *mensaje,int *numero)
{
    char linea[80];
    char *fin;
    if(!leerLinea(mensaje,linea,sizeof(linea)))
    {
        return 0;
    }
    long val=strtol(linea,&fin,10);
    while(isspace((unsigned char)*fin))
    {
        fin++;
    }
    if(fin==linea || *fin || val<INT_MIN || val>INT_MAX)
    {
        printf("Numero incorrecto.\n");
        return -1;
    }
    *numero=(int)val;
    return 1;
}
void guardarResultado(void *dato,void *contexto)
{
    Arbol *arbol=contexto;
    if(!insertarArbol(arbol,(Libro*)dato))
    {
        printf("No se pudo reservar memoria para el arbol.\n");
    }
}
void buscarExacto(Biblioteca *b,TipoIndice tipo,Libro *clave,CompararLibro ordenar)
{
    Arbol arbol=
    {
        NULL,ordenar,0
    };
    visitarCoincidencias(&b->tablas[tipo],clave,guardarResultado,&arbol);
    imprimirArbolOrdenado(&arbol);
    liberarArbol(&arbol);
}
void buscarIniciales(Biblioteca *b,TipoIndice tipo,CompararLibro ordenar,const char *texto)
{
    char inferior[80],superior[80];
    if(!leerLinea("Inicial inferior: ",inferior,sizeof(inferior)))
    {
        return;
    }
    if(!leerLinea("Inicial superior: ",superior,sizeof(superior)))
    {
        return;
    }
    int min=inicial(inferior),max=inicial(superior);
    if(!isalpha(min) || !isalpha(max) || min>max)
    {
        printf("Rango de iniciales incorrecto.\n");
        return;
    }
    Arbol resultado=
    {
        NULL,ordenar,0
    };
    for(int letra=min;letra<=max;letra++)
    {
        Libro clave=
        {
            0
        }
        ;
        if(tipo==INICIAL_TITULO)
        {
            clave.titulo[0]=(char)letra;
        }
        else
        {
            clave.autor[0]=(char)letra;
        }
        visitarCoincidencias(&b->tablas[tipo],&clave,guardarResultado,&resultado);
    }
    printf("\nResultados por %s (%c - %c):\n",texto,min,max);
    imprimirArbolOrdenado(&resultado);
    liberarArbol(&resultado);
}
void buscarAnios(Biblioteca *b)
{
    int opcion,desde,hasta;
    if(leerNumero("\n1. Buscar por anio\n2. Buscar por rango de anios\nOpcion: ",&opcion)!=1)
    {
        return;
    }
    if(opcion!=1 && opcion!=2)
    {
        printf("Opcion incorrecta\n");
        return;
    }
    if(leerNumero(opcion==1?"Anio de publicacion: ":"Anio inferior: ",&desde)!=1)
    {
        return;
    }
    hasta=desde;
    if(opcion==2 && leerNumero("Anio superior: ",&hasta)!=1)
    {
        return;
    }
    if(desde>hasta || desde<0 || hasta>9999)
    {
        printf("Rango de anios incorrecto.\n");
        return;
    }
    Arbol resultados=
    {
        NULL,opcion==1?ordenTitulo:ordenAnio,0
    };
    /* Las consultas se ejecutan SOBRE la tabla hash de anio. */
    for(int anio=desde;anio<=hasta;anio++)
    {
        Libro clave=
        {
            0
        }
        ;
        clave.fecha=anio;
        visitarCoincidencias(&b->tablas[ANIO],&clave,guardarResultado,&resultados);
    }
    imprimirArbolOrdenado(&resultados);
    liberarArbol(&resultados);
}
void buscarPorTitulo(Biblioteca *b)
{
    int opcion;
    if(leerNumero("\n1. Buscar por titulo\n2. Buscar por rango de iniciales\nOpcion: ",&opcion)!=1)
    {
        return;
    }
    if(opcion==1)
    {
        Libro clave=
        {
            0
        }
        ;
        if(leerLinea("Titulo: ",clave.titulo,sizeof(clave.titulo)))
        {
            buscarExacto(b,TITULO,&clave,ordenTitulo);
        }
    }
    else if(opcion==2)
    {
        buscarIniciales(b,INICIAL_TITULO,ordenTitulo,"titulo");
    }
    else
    {
        printf("Opcion incorrecta\n");
    }
}
void buscarPorAutor(Biblioteca *b)
{
    int opcion;
    if(leerNumero("\n1. Buscar por autor\n2. Buscar por rango de iniciales\nOpcion: ",&opcion)!=1)
    {
        return;
    }
    if(opcion==1)
    {
        Libro clave=
        {
            0
        }
        ;
        if(leerLinea("Autor: ",clave.autor,sizeof(clave.autor)))
        {
            buscarExacto(b,AUTOR,&clave,ordenAnio);
        }
    }
    else if(opcion==2)
    {
        buscarIniciales(b,INICIAL_AUTOR,ordenAutor,"autor");
    }
    else
    {
        printf("Opcion incorrecta\n");
    }
}
void buscarPorISBN(Biblioteca *b)
{
    Libro clave=
    {
        0
    };
    if(!leerLinea("ISBN: ",clave.isbn,sizeof(clave.isbn)))
    {
        return;
    }
    buscarExacto(b,ISBN,&clave,ordenTitulo);
}
void eliminarPorISBN(Biblioteca *b)
{
    Libro clave=
    {
        0
    };
    if(!leerLinea("ISBN del libro a eliminar: ",clave.isbn,sizeof(clave.isbn)))
    {
        return;
    }
    Libro *libro=fn_searchKey(&b->tablas[ISBN],&clave);
    if(!libro)
    {
        printf("No se encontro ese ISBN.\n");
        return;
    }
    for(int i=0;i<TOTAL_TABLAS;i++)
    {
        if(fn_deletePointer(&b->tablas[i],libro)!=libro)
        {
            fprintf(stderr,"Error: no se encontro el libro en el indice %d.\n",i);
        }
    }
    printf("\nLibro eliminado:\n");
    imprimirLibro(libro);
    printf("\n");
}
