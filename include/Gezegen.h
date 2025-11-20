#ifndef GEZEGEN_H
#define GEZEGEN_H

#include "Zaman.h"
#include "boolean.h"
#include "UzayAraciList.h"


struct GEZEGEN {
    char* gezegenAdi;
    int gezegenTuruKodu; 
    int gunKacSaat;
    Zaman gezegenYerelZamani; 
    double yaslanmaCarpani; 
    int nufus;

    void (*yerelZamanIlerlet)(struct GEZEGEN*);
    void (*nufusGuncelle)(struct GEZEGEN*, UzayAraciList);
    char* (*getGezegenAdi)( struct GEZEGEN*);
    Zaman (*getGezegenYerelZamani)( struct GEZEGEN*);
    char* (*getGezegenTuruAdi)( struct GEZEGEN*);
    void (*delete_Gezegen)(struct GEZEGEN*); 
    void (*yaslanmaCarpaniAyarla)();
};

typedef struct GEZEGEN* Gezegen;


Gezegen new_Gezegen(char*, int, int, Zaman);
void delete_Gezegen(Gezegen);


void yerelZamanIlerlet(Gezegen);
void nufusGuncelle(Gezegen, UzayAraciList);
char* getGezegenAdi( Gezegen);
Zaman getGezegenYerelZamani( Gezegen);
char* getGezegenTuruAdi( Gezegen);

#endif