#ifndef KISI_H
#define KISI_H

#include "boolean.h"
#include <stdio.h> 


struct KISI {
    char* isim;
    int yas;
    double kalanOmur; 
    char* bulunduguUzayAraciAdi; 
    Boolean hayattaMi;

    void (*omurAzalt)(struct KISI*, double);
    char* (*toString)( struct KISI*); 
    void (*delete_Kisi)(struct KISI*);
};

typedef struct KISI* Kisi;

Kisi new_Kisi( char*, int, double,  char*);

void omurAzalt(Kisi, double);
char* toString( Kisi);
void delete_Kisi(Kisi);

#endif