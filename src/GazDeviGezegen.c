/**
* @file GazDeviGezegen.c
* @description Gezegen sınıfından kalıtım alan GazDeviGezegen sınıfı benzetimi
* @course 2-A
* @assignment Odev-2
* @date 12.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "GazDeviGezegen.h"
#include <stdlib.h>
#include <stdio.h>

//GazDeviGezegen sınıfının kurucu metodu
GazDeviGezegen new_GazDeviGezegen( char* ad, int gunSaat, Zaman baslangicTarihi) {
    GazDeviGezegen this = (GazDeviGezegen)malloc(sizeof(struct GAZ_DEVI_GEZEGEN));
    if (!this) {
        perror("new_GazDeviGezegen: Malloc failed");
        exit(EXIT_FAILURE);
    }
    this->super =new_Gezegen( ad, 1, gunSaat, baslangicTarihi);
    if (!this->super->gezegenAdi) { 
        free(this);
        exit(EXIT_FAILURE);
    }
    yaslanmacarpaniayarla(this);
    this->super->yaslanmaCarpaniAyarla = &yaslanmacarpaniayarla;
    this->super->delete_Gezegen = (void (*)(struct GEZEGEN*))delete_GazDeviGezegen;
    return this;
}
//GazDeviGezegen sınıfının yaslanmaCarpanını ayarlayan metodu
void yaslanmacarpaniayarla(GazDeviGezegen this) {
    this->super->yaslanmaCarpani = 0.1;
}
//GazDeviGezegen sınıfının yıkıcı metodu
void delete_GazDeviGezegen(GazDeviGezegen this) {
    if (!this) return;
    free(this->super);
    free(this);
}