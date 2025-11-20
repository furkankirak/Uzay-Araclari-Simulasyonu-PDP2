/**
* @file Kisi.c
* @description Kişi sınıfı benzetimi, kişinin ömrünü yönetir, hayatta olup olmadığını takip eder, bilglerini string olarak döndürür.
* @course 2-A
* @assignment Odev-2
* @date 10.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/

#include "Kisi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Kişinin kalan ömrünü azaltan ve hayatta olup olmadığını kontrol eden metod
void omurAzalt(Kisi this, double azalmaOraniCarpan) {
    if (!this || !this->hayattaMi) return;

    this->kalanOmur -= (1.0 * azalmaOraniCarpan);
    if (this->kalanOmur <= 0) {
        this->kalanOmur = 0;
        this->hayattaMi = false;
    }
}

//Kişinin bilgilerini string olarak döndüren metod
char* toString( Kisi this) {
    if (!this) {
        char* na_str = strdup("N/A");
        if (!na_str) { perror("toString: strdup N/A failed"); exit(EXIT_FAILURE); }
        return na_str;
    }
    char* buffer = (char*)malloc(200 * sizeof(char));
    if (!buffer) { perror("toString: Malloc failed"); exit(EXIT_FAILURE); }
    sprintf(buffer, "Kisi[Isim: %s, Yas: %d, KalanOmur: %.2f, Hayatta: %s, Arac: %s]",
            this->isim ? this->isim : "N/A",
            this->yas,
            this->kalanOmur,
            this->hayattaMi ? "Evet" : "Hayir",
            this->bulunduguUzayAraciAdi ? this->bulunduguUzayAraciAdi : "N/A");
    return buffer;
}
//Kişi sınıfının yıkıcı metodu
void delete_Kisi(Kisi this) {
    if (!this) return;
    free(this->isim); 
    free(this->bulunduguUzayAraciAdi); 
    free(this);
}
//Kisi sınıfının kurucu metodu
Kisi new_Kisi( char* isim, int yas, double kalanOmur,  char* uzayAraciAdi) {
    Kisi this = (Kisi)malloc(sizeof(struct KISI));
    if (!this) {
        perror("new_Kisi: Malloc failed for KisiStruct");
        exit(EXIT_FAILURE);
    }

    this->isim = isim ? strdup(isim) : NULL;
    if (isim && !this->isim) {
        perror("new_Kisi: Malloc failed for isim");
        free(this); 
        exit(EXIT_FAILURE);
    }

    this->yas = yas;
    this->kalanOmur = kalanOmur;

    this->bulunduguUzayAraciAdi = uzayAraciAdi ? strdup(uzayAraciAdi) : NULL;
     if (uzayAraciAdi && !this->bulunduguUzayAraciAdi) {
        perror("new_Kisi: Malloc failed for uzayAraciAdi");
        free(this->isim);
        free(this);
        exit(EXIT_FAILURE);
    }

    this->hayattaMi = true;

    this->omurAzalt = &omurAzalt;
    this->toString = &toString;
    this->delete_Kisi = &delete_Kisi;
    

    return this;
}
