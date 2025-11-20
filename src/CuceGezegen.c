/**
* @file CuceGezegen.c
* @description Gezegen sınıfından kalıtım alan CuceGezegen sınıfı benzetimi
* @course 2-A
* @assignment Odev-2
* @date 12.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "CuceGezegen.h"
#include <stdlib.h>
#include <stdio.h>

//CuceGezegen sınıfının kurucu metodu
CuceGezegen new_CuceGezegen( char* ad, int gunSaat, Zaman baslangicTarihi) {
    CuceGezegen this = (CuceGezegen)malloc(sizeof(struct CUCE_GEZEGEN));
    if (!this) {
        perror("new_CuceGezegen: Malloc failed");
        exit(EXIT_FAILURE);
    }
    this->super =new_Gezegen(ad, 3, gunSaat, baslangicTarihi);
    if (!this->super->gezegenAdi) { 
        free(this);
        exit(EXIT_FAILURE);
    }
    yaslanmacarpaniAyarla(this);
    this->super->yaslanmaCarpaniAyarla = &yaslanmacarpaniAyarla;
    this->super->delete_Gezegen = (void (*)(struct GEZEGEN*))delete_CuceGezegen;
    return this;
}
//CuceGezegen sınıfının yaslanmaCarpanını ayarlayan override edilmiş abstract metodu
void yaslanmacarpaniAyarla(CuceGezegen this) {
    this->super->yaslanmaCarpani = 0.01;
}
//CuceGezegen sınıfının yıkıcı metodu
void delete_CuceGezegen(CuceGezegen this) {
    if (!this) return;
    free(this->super);
    free(this);
}