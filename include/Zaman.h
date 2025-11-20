#ifndef ZAMAN_H
#define ZAMAN_H

#include "boolean.h"
#include <time.h> 


struct ZAMAN {
    int yil;
    int ay;   
    int gun;  
    int saat; 

    void (*saatIlerlet)(struct ZAMAN*, int);
    void (*standartSaatIlerlet)(struct ZAMAN*);
    struct ZAMAN* (*ilerlet)( struct ZAMAN*, long, int);
    int (*compareTo)( struct ZAMAN*,  struct ZAMAN*);
    char* (*toStringZaman)( struct ZAMAN*);
    char* (*toGunAyYilString)( struct ZAMAN*);
    struct ZAMAN* (*klon)( struct ZAMAN*);
    void (*delete_Zaman)(struct ZAMAN*);
};

typedef struct ZAMAN* Zaman;

Zaman new_Zaman(int, int, int, int);
Zaman new_ZamanFromDate(int, int, int);
Zaman new_ZamanFromString( char*);

void saatIlerlet(Zaman, int);
void standartSaatIlerlet(Zaman);
Zaman ilerlet( Zaman, long, int);
int compareTo( Zaman,  Zaman);
char* toStringZaman( Zaman);
char* toGunAyYilString( Zaman);
Zaman klon( Zaman);
void delete_Zaman(Zaman); 

#endif