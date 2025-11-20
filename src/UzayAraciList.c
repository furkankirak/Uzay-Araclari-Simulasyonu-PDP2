/**
* @file UzayAraciList.c
* @description Uzay aracı listesi sınıfı, uzay aracılarının listesini tutar. Liste üzerindeki ekleme, silme, getirme, sayma işlemlerini içerir.
* @course 2-A
* @assignment Odev-2
* @date 15.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "UzayAraciList.h" 
#include <stdio.h>
#include <stdlib.h>
//Uzay aracı listesine yeni bir uzay aracı ekler
void ekleUzayAraciList(UzayAraciList this, UzayAraci arac) {
    if (!this) return;
    if (this->sayi >= this->kapasite) {
        this->kapasite = (this->kapasite == 0) ? 10 : this->kapasite * 2;
        UzayAraci* yeni_araclar = (UzayAraci*)realloc(this->araclar, this->kapasite * sizeof(UzayAraci));
        if (!yeni_araclar) {
            perror("UzayAraciList_add_internal: Realloc failed");
            return;
        }
        this->araclar = yeni_araclar;
    }
    this->araclar[this->sayi++] = arac;
}
//Uzay aracı listesinden belirli bir indexteki uzay aracını getirir
UzayAraci getirUzayAraciList( UzayAraciList this, int index) {
    if (!this || index < 0 || index >= this->sayi) return NULL;
    return this->araclar[index];
}
//UzayAracıListesindeki uzay aracı sayısını döndürür
int adetUzayAraciList( UzayAraciList this) {
    return this ? this->sayi : 0;
}
//UzayAracList yıkıcı metodu
void delete_UzayAraciList(UzayAraciList this, Boolean delete_icerik) {
    if (!this) return;
    if (delete_icerik) {
        for (int i = 0; i < this->sayi; ++i) {
            if (this->araclar[i] && this->araclar[i]->delete_UzayAraci) {
                this->araclar[i]->delete_UzayAraci(this->araclar[i]);
            }
        }
    }
    free(this->araclar);
    free(this);
}
//UzayAracList kurucu metodu
UzayAraciList new_UzayAraciList(int baslangic_kapasite) {
    UzayAraciList this = (UzayAraciList)malloc(sizeof(struct UZAY_ARACI_LISTESI));
    if (!this) {
        perror("UzayAraciListOlustur: Malloc failed for list struct");
        exit(EXIT_FAILURE);
    }
    this->sayi = 0;
    this->kapasite = baslangic_kapasite > 0 ? baslangic_kapasite : 10;
    this->araclar = (UzayAraci*)malloc(this->kapasite * sizeof(UzayAraci));
    if (!this->araclar) {
        perror("UzayAraciListOlustur: Malloc failed for araclar array");
        free(this);
        exit(EXIT_FAILURE);
    }
    this->ekleUzayAraciList = &ekleUzayAraciList;
    this->getirUzayAraciList = &getirUzayAraciList;
    this->adetUzayAraciList = &adetUzayAraciList;
    this->delete_UzayAraciList = &delete_UzayAraciList;
    return this;
}