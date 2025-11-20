/**
* @file KayacGezegen.c
* @description Gezegen sınıfından kalıtım alan KayacGezegen sınıfı benzetimi
* @course 2-A
* @assignment Odev-2
* @date 12.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "KayacGezegen.h"
#include <stdlib.h> 
#include <stdio.h> 
//KayacGezegen sınıfının kurucu metodu
KayacGezegen new_KayacGezegen( char* ad, int gunSaat, Zaman baslangicTarihi) {
    KayacGezegen this = (KayacGezegen)malloc(sizeof(struct KAYAC_GEZEGEN));
    if (!this) {
        perror("new_KayacGezegen: Malloc failed");
        exit(EXIT_FAILURE);
    }
    this->super =new_Gezegen( ad, 0, gunSaat, baslangicTarihi);
    if (!this->super->gezegenAdi) { 
        free(this);
        exit(EXIT_FAILURE);
    }
    yaslanmaCarpaniAyarla(this);
    this->super->yaslanmaCarpaniAyarla = &yaslanmaCarpaniAyarla;
    this->super->delete_Gezegen = (void (*)(struct GEZEGEN*))delete_KayacGezegen; 
    return this;
}
//KayacGezegen sınıfının yaslanmaCarpanını ayarlayan metodu
void yaslanmaCarpaniAyarla(KayacGezegen this) {
    this->super->yaslanmaCarpani = 1.0;
}
//KayacGezegen sınıfının yıkıcı metodu
void delete_KayacGezegen(KayacGezegen this) {
    if (!this) return;
    free(this->super);
    free(this); 
}
