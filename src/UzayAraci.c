/**
* @file UzayAraci.c
* @description Uzay aracı sınıfı, uzay aracının yolcularını, durumunu, hareketini, yok edilmesini kontrol eder.
* @course 2-A
* @assignment Odev-2
* @date 10.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/

#include "UzayAraci.h"
#include "Kisi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Uzay aracına yeni bir yolcu ekler
void yolcuEkle(UzayAraci this, Kisi kisi) {
    if (this && this->yolcular && this->yolcular->ekleKisiList) {
        this->yolcular->ekleKisiList(this->yolcular, kisi);
    }
}
// Uzay aracının durumunu günceller
void durumGuncelle(UzayAraci this) {
    if (!this || !this->durum ) return; // Önceki durum null ise veya araç null ise işlem yapma
    if (strcmp(this->durum, "IMHA") == 0) return; // Zaten IMHA ise tekrar işlem yapma


    Boolean tumYolcularOlduVeyaBos = true; // Başlangıçta tüm yolcuların öldüğünü veya listenin boş olduğunu varsayalım
    if (this->yolcular && this->yolcular->adetKisiList(this->yolcular) > 0) {
        // Yolcu listesi dolu, hayatta kalan var mı kontrol et
        tumYolcularOlduVeyaBos = true;
        for (int i = 0; i < this->yolcular->adetKisiList(this->yolcular); ++i) {
            Kisi yolcu = this->yolcular->getirKisiList(this->yolcular, i);
            if (yolcu && yolcu->hayattaMi) {
                tumYolcularOlduVeyaBos = false; // Hayatta kalan bir yolcu bulundu
                break;
            }
        }
    } else {
        // Yolcu listesi boşsa, herkes ölmüştür
        tumYolcularOlduVeyaBos = true;
    }

    // Eğer  ya tüm yolcular öldü ya da liste en baştan beri boşsa araç durumu ne olursa olsun imha edilir
    if (tumYolcularOlduVeyaBos) {
        // Araç zaten IMHA edilmişse tekrar işlem yapma
        if (strcmp(this->durum, "IMHA") != 0) {
            free(this->durum);
            this->durum = strdup("IMHA");
            if (!this->durum) { perror("durumGuncelle: strdup IMHA failed"); exit(EXIT_FAILURE); }
            this->hedefeKalanSaat = 0;
        }
    }
}
// Uzay aracını hareket ettirir
void hareketEt(UzayAraci this) {
    if (this && this->durum && strcmp(this->durum, "Yolda") == 0 && this->hedefeKalanSaat > 0) {
        this->hedefeKalanSaat--;
    }
}

//Uzay aracının yıkıcı metodu
void delete_UzayAraci(UzayAraci this) {
    if (!this) return;
    free(this->uzayAraciAdi);
    free(this->cikisGezegeniAdi);
    free(this->varisGezegeniAdi);
    if (this->cikisTarihi && this->cikisTarihi->delete_Zaman) {
        this->cikisTarihi->delete_Zaman(this->cikisTarihi);
    }
    free(this->durum);
    if (this->yolcular && this->yolcular->delete_KisiList) {
        this->yolcular->delete_KisiList(this->yolcular, false);
    }
    free(this->mevcutKonumGezegenAdi);
    if (this->hesaplananHedefeVarisTarihi && this->hesaplananHedefeVarisTarihi->delete_Zaman) {
        this->hesaplananHedefeVarisTarihi->delete_Zaman(this->hesaplananHedefeVarisTarihi);
    }
    free(this);
}

//Uzay aracını kurucu metodu
UzayAraci new_UzayAraci(const char* ad, const char* cikisGezAdi, const char* varisGezAdi,
                           Zaman cikisZamani, int mesafe) {
    UzayAraci this = (UzayAraci)malloc(sizeof(struct UZAY_ARACI));
    if (!this) {
        perror("UzayAraciOlustur: Malloc failed for UzayAraciStruct");
        exit(EXIT_FAILURE);
    }

    this->uzayAraciAdi = ad ? strdup(ad) : NULL;
    this->cikisGezegeniAdi = cikisGezAdi ? strdup(cikisGezAdi) : NULL;
    this->varisGezegeniAdi = varisGezAdi ? strdup(varisGezAdi) : NULL;

    this->cikisTarihi = cikisZamani && cikisZamani->klon ? cikisZamani->klon(cikisZamani) : NULL;
    if (cikisZamani && !this->cikisTarihi) {
         (stderr, "UzayAraciOlustur: Cikis tarihi klonlanamadi.\n");
         free(this->uzayAraciAdi); free(this->cikisGezegeniAdi); free(this->varisGezegeniAdi);
         free(this);
         exit(EXIT_FAILURE);
    }

    this->toplamMesafeSaat = mesafe;
    this->hedefeKalanSaat = mesafe;
    this->durum = strdup("Bekliyor"); // Başlangıç durumu "Bekliyor"
    if (!this->durum) { perror("UzayAraciOlustur: strdup Bekliyor failed"); delete_UzayAraci(this); exit(EXIT_FAILURE); }

    this->yolcular = new_KisiList(5);
    if (!this->yolcular) {
        (stderr, "UzayAraciOlustur: Yolcu listesi olusturulamadi.\n");
        delete_UzayAraci(this); // Kısmi oluşturulmuş nesneyi temizle
        exit(EXIT_FAILURE);
    }

    this->mevcutKonumGezegenAdi = NULL;
    this->hesaplananHedefeVarisTarihi = NULL;

    if ((ad && !this->uzayAraciAdi) ||
        (cikisGezAdi && !this->cikisGezegeniAdi) ||
        (varisGezAdi && !this->varisGezegeniAdi)) {
        perror("UzayAraciOlustur: Malloc failed for string members");
        delete_UzayAraci(this);
        exit(EXIT_FAILURE);
    }

    this->yolcuEkle = &yolcuEkle;
    this->durumGuncelle = &durumGuncelle;;
    this->hareketEt = &hareketEt;
    this->delete_UzayAraci = &delete_UzayAraci;

    return this;
}