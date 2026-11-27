#include "HashQ.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
int esPrimo(unsigned int n)
{
    if(n<2)
    {
        return 0;
    }
    for(unsigned int i=2;i<=n/i;i++)
    {
        if(n%i==0)
        {
            return 0;
        }
    }
    return 1;
}
unsigned int siguientePrimo(unsigned int n)
{
    if(n<3)
    {
        n=3;
    }
    while(!esPrimo(n))
    {
        n++;
    }
    return n;
}
int fn_hashQ(HashQTable tabla,int key)
{
    unsigned int k=(unsigned int)key;
    return tabla.len ? (int)(k%tabla.len) : 0;
}
int fn_rehashQ(HashQTable tabla,int index,int k)
{
    return tabla.len ? (int)(((unsigned long long)index+(unsigned long long)k*k)%tabla.len) : 0;
}
int inicializarHashQ(HashQTable *t,unsigned int cap,fn_folding folding,fn_comparar comparar)
{
    if(!t || !folding || !comparar)
    {
        return 0;
    }
    *t=(HashQTable)
    {
        0
    };
    t->len=siguientePrimo(cap);
    t->table=calloc(t->len,sizeof(void*));
    if(!t->table)
    {
        t->len=0;
        return 0;
    }
    t->folding=folding;
    t->comparar=comparar;
    t->min=30;
    t->max=60;
    t->fixed=60;
    return 1;
}
void liberarHashQ(HashQTable *t)
{
    free(t->table);
    t->table=NULL;
    t->len=0;
    t->cant=0;
}
int insertarSinRemap(HashQTable *t,void *dato)
{
    unsigned int inicio=(unsigned int)fn_hashQ(*t,t->folding(dato));
    int libre=-1;
    for(unsigned int k=0;k<t->len;k++)
    {
        unsigned int pos=(unsigned int)fn_rehashQ(*t,(int)inicio,(int)k);
        if(t->table[pos]==t)
        {
            if(libre<0)
            {
                libre=(int)pos;
            }
        }
        else if(t->table[pos]==NULL)
        {
            if(libre<0)
            {
                libre=(int)pos;
            }
            break;
        }
    }
    if(libre<0)
    {
        return 0;
    }
    t->table[libre]=dato;
    t->cant++;
    return 1;
}
/* Construir tabla nueva sin perder los indices si falla una reserva. */
int reconstruir(HashQTable *t,unsigned int deseada)
{
    HashQTable nueva=*t;
    nueva.len=siguientePrimo(deseada);
    nueva.cant=0;
    nueva.table=calloc(nueva.len,sizeof(void*));
    if(!nueva.table)
    {
        return 0;
    }
    for(unsigned int i=0;i<t->len;i++)
    {
        void *dato=t->table[i];
        if(dato && dato!=t && !insertarSinRemap(&nueva,dato))
        {
            free(nueva.table);
            return 0;
        }
    }
    free(t->table);
    *t=nueva;
    return 1;
}
void remap(HashQTable *t)
{
    if(!t || !t->table)
    {
        return;
    }
    if(t->cant==0)
    {
        /* No es posible mantener 30% con una tabla vacia. */
        if(t->len!=3)
        {
            reconstruir(t,3);
        }
        return;
    }
    double carga=(100.0*t->cant)/t->len;
    if(carga < t->min || carga > t->max)
    {
        unsigned int deseada=(unsigned int)((100ULL*t->cant+t->fixed-1)/t->fixed);
        if(deseada<3)
        {
            deseada=3;
        }
        /* Sondeo cuadratico: reintentar con mas capacidad cuando se agota la secuencia. */
        for(int intentos=0;intentos<10;intentos++)
        {
            if(reconstruir(t,deseada))
            {
                return;
            }
            deseada=siguientePrimo(deseada*2+1);
        }
    }
}
int fn_insertKey(HashQTable *t,void *dato)
{
    if(!t || !dato || !t->table)
    {
        return 0;
    }
    for(int intento=0;intento<10;intento++)
    {
        if(insertarSinRemap(t,dato))
        {
            remap(t);
            return 1;
        }
        if(!reconstruir(t,t->len*2+1))
        {
            return 0;
        }
    }
    return 0;
}
size_t visitarCoincidencias(HashQTable *t,void *clave,fn_visitar visitar,void *ctx)
{
    if(!t || !t->table || !clave)
    {
        return 0;
    }
    unsigned int inicio=(unsigned int)fn_hashQ(*t,t->folding(clave));
    size_t total=0;
    for(unsigned int k=0;k<t->len;k++)
    {
        unsigned int p=(unsigned int)fn_rehashQ(*t,(int)inicio,(int)k);
        void *dato=t->table[p];
        if(!dato)
        {
            break;
        }
        if(dato!=t && t->comparar(dato,clave)==0)
        {
            total++;
            if(visitar)
            {
                visitar(dato,ctx);
            }
        }
    }
    return total;
}
void* fn_searchKey(HashQTable *t,void *clave)
{
    if(!t || !t->table || !clave)
    {
        return NULL;
    }
    unsigned int inicio=(unsigned int)fn_hashQ(*t,t->folding(clave));
    for(unsigned int k=0;k<t->len;k++)
    {
        unsigned int p=(unsigned int)fn_rehashQ(*t,(int)inicio,(int)k);
        void *dato=t->table[p];
        if(!dato)
        {
            break;
        }
        if(dato!=t && t->comparar(dato,clave)==0)
        {
            return dato;
        }
    }
    return NULL;
}
void* fn_deletePointer(HashQTable *t,void *dato)
{
    if(!t || !t->table || !dato)
    {
        return NULL;
    }
    unsigned int inicio=(unsigned int)fn_hashQ(*t,t->folding(dato));
    for(unsigned int k=0;k<t->len;k++)
    {
        unsigned int p=(unsigned int)fn_rehashQ(*t,(int)inicio,(int)k);
        if(!t->table[p])
        {
            break;
        }
        if(t->table[p]==dato)
        {
            t->table[p]=t;
            t->cant--;
            remap(t);
            return dato;
        }
    }
    return NULL;
}
