/**
* @file Gezegen.c
* @description Gezegen sınıflarına kalıtım veren Gezegen sınıfı, Gezegen sınıflarının ortak özelliklerini içerir, yerel zaman yönetimi, nüfus takibi, gezegen bilgilerinin yönetimini içerir.
* @course 2-A
* @assignment Odev-2
* @date 10.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "Gezegen.h"
#include "UzayAraci.h" 
#include "Kisi.h"       
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Gezegenin yerel zamanını ilerleten metod
void yerelZamanIlerlet(Gezegen this) {
    if (this && this->gezegenYerelZamani && this->gezegenYerelZamani->saatIlerlet) {
        this->gezegenYerelZamani->saatIlerlet(this->gezegenYerelZamani, this->gunKacSaat);
    }
}

//Gezegenin nüfusunu güncelleyen metod
void nufusGuncelle(Gezegen this, UzayAraciList tumAraclar) {
    if (!this || !tumAraclar) return;
    this->nufus = 0;
    for (int i = 0; i < tumAraclar->adetUzayAraciList(tumAraclar); ++i) {
        UzayAraci arac = tumAraclar->getirUzayAraciList(tumAraclar, i);
        if (arac && arac->mevcutKonumGezegenAdi && this->gezegenAdi &&
            strcmp(arac->mevcutKonumGezegenAdi, this->gezegenAdi) == 0 &&
            arac->durum && (strcmp(arac->durum, "Bekliyor") == 0 || strcmp(arac->durum, "Vardi") == 0) ) {
            if (arac->yolcular) {
                 for (int j = 0; j < arac->yolcular->adetKisiList(arac->yolcular); ++j) {
                    Kisi kisi = arac->yolcular->getirKisiList(arac->yolcular, j);
                    if (kisi && kisi->hayattaMi) {
                        this->nufus++;
                    }
                }
            }
        }
    }
}
//Gezegenin adını döndüren metod
char* getGezegenAdi(Gezegen this) {
    return this ? this->gezegenAdi : NULL;
}
//Gezegenin yerel zamanını döndüren metod
Zaman getGezegenYerelZamani(Gezegen this) {
    return this ? this->gezegenYerelZamani : NULL;
}
//Gezegenin türünün adını döndüren metod
char* getGezegenTuruAdi(Gezegen this) {
    if (!this) return "Bilinmiyor";
    switch (this->gezegenTuruKodu) {
        case 0: return "Kayac Gezegen";
        case 1: return "Gaz Devi Gezegen";
        case 2: return "Buz Devi Gezegen";
        case 3: return "Cuce Gezegen";
        default: return "Bilinmeyen Gezegen Turu";
    }
}

//Gezegen sınıfının kurucu metodu
Gezegen new_Gezegen(char* ad, int turKodu, int gunSaat, Zaman baslangicTarihi) {
    Gezegen this = (Gezegen)malloc(sizeof(struct GEZEGEN));

    this->gezegenAdi = ad ? strdup(ad) : NULL;
    if (ad && !this->gezegenAdi) { perror("new_Gezegen: strdup ad failed"); exit(EXIT_FAILURE); }

    this->gezegenTuruKodu = turKodu;
    this->gunKacSaat = gunSaat;
    this->gezegenYerelZamani = baslangicTarihi && baslangicTarihi->klon ? baslangicTarihi->klon(baslangicTarihi) : NULL;
    
    if (baslangicTarihi && !this->gezegenYerelZamani) {
        fprintf(stderr, "new_Gezegen: Bellek hatasi (zaman klonlama).\n");
        free(this->gezegenAdi); 
        this->gezegenAdi = NULL;
    }

    this->nufus = 0;
    this->yaslanmaCarpani = 1.0; 

    this->yerelZamanIlerlet = &yerelZamanIlerlet;
    this->nufusGuncelle = &nufusGuncelle;
    this->getGezegenAdi = &getGezegenAdi;
    this->getGezegenYerelZamani = &getGezegenYerelZamani;
    this->getGezegenTuruAdi = &getGezegenTuruAdi;
    this->delete_Gezegen = &delete_Gezegen; 
    return this;
}
//Gezegen sınıfının yıkıcı metodu
void delete_Gezegen(Gezegen this) { 
    if (!this) return;
    free(this->gezegenAdi);
    if (this->gezegenYerelZamani && this->gezegenYerelZamani->delete_Zaman) {
        this->gezegenYerelZamani->delete_Zaman(this->gezegenYerelZamani);
    }
}