#ifndef UZAYARACI_H
#define UZAYARACI_H

#include "Zaman.h"    
#include "KisiList.h"
#include "boolean.h"


struct UZAY_ARACI {
    char* uzayAraciAdi;
    char* cikisGezegeniAdi;
    char* varisGezegeniAdi;
    Zaman cikisTarihi; 
    int toplamMesafeSaat;
    int hedefeKalanSaat;
    char* durum;
    KisiList yolcular; 
    
    char* mevcutKonumGezegenAdi; 
    Zaman hesaplananHedefeVarisTarihi; 

    void (*yolcuEkle)(struct UZAY_ARACI*, Kisi);
    void (*durumGuncelle)(struct UZAY_ARACI*);
    void (*hareketEt)(struct UZAY_ARACI*);
    void (*delete_UzayAraci)(struct UZAY_ARACI*);
} ;

typedef struct UZAY_ARACI* UzayAraci;

UzayAraci new_UzayAraci(const char*, const char*, const char*, Zaman, int);

void yolcuEkle(UzayAraci, Kisi);
void durumGuncelle(UzayAraci);
void hareketEt(UzayAraci);
void delete_UzayAraci(UzayAraci);

#endif