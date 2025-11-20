/**
* @file BuzDeviGezegen.c
* @description Gezegen sınıfından kalıtım alan BuzDeviGezegen sınıfı benzetimi
* @course 2-A
* @assignment Odev-2
* @date 12.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "BuzDeviGezegen.h"
#include <stdlib.h>
#include <stdio.h>

//BuzDeviGezegen sınıfının kurucu metodu
BuzDeviGezegen new_BuzDeviGezegen( char* ad, int gunSaat, Zaman baslangicTarihi) {
    BuzDeviGezegen this = (BuzDeviGezegen)malloc(sizeof(struct BUZ_DEVI_GEZEGEN));
    if (!this) {
        perror("new_BuzDeviGezegen: Malloc failed");
        exit(EXIT_FAILURE);
    }
    this->super = new_Gezegen(ad, 2, gunSaat, baslangicTarihi);
     if (!this->super->gezegenAdi) { 
        free(this);
        exit(EXIT_FAILURE);
    }
    yaslanmaCarpaniayarla(this);
    this->super->yaslanmaCarpaniAyarla = &yaslanmaCarpaniayarla;
    this->super->delete_Gezegen = (void (*)(struct GEZEGEN*))delete_BuzDeviGezegen;
    return this;
}
//BuzDeviGezegen sınıfının yaslanmaCarpanını ayarlayan override edilmiş abstract metodu
void yaslanmaCarpaniayarla(BuzDeviGezegen this) {
    this->super->yaslanmaCarpani = 0.5;
}
//BuzDeviGezegen sınıfının yıkıcı metodu
void delete_BuzDeviGezegen(BuzDeviGezegen this) {
    if (!this) return;
    free(this->super);
    free(this);
}