/**
* @file GezegenListesi.c
* @description Gezegen listesi sınıfı, gezegenlerin listesini tutar. Liste üzerindeki ekleme, silme, getirme, sayma işlemlerini içerir.
* @course 2-A
* @assignment Odev-2
* @date 15.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "Gezegen.h" 
#include "GezegenListesi.h" 
#include <stdio.h>
#include <stdlib.h>
//Gezegen listesine gezegen eklemek için kullanılan metod
void ekleGezegenList(GezegenList this, Gezegen gezegen) {
    if (!this) return;
    if (this->sayi >= this->kapasite) {
        this->kapasite = (this->kapasite == 0) ? 5 : this->kapasite * 2;
        Gezegen* yeni_gezegenler = (Gezegen*)realloc(this->gezegenler_dizisi, this->kapasite * sizeof(Gezegen));
        if (!yeni_gezegenler) {
            perror("listEkle: Realloc failed");
            return;
        }
        this->gezegenler_dizisi = yeni_gezegenler;
    }
    this->gezegenler_dizisi[this->sayi++] = gezegen;
}
//Gezegen listesinden gezegen getirmek için kullanılan metod
Gezegen getirGezegenList( GezegenList this, int index) {
    if (!this || index < 0 || index >= this->sayi) return NULL;
    return this->gezegenler_dizisi[index];
}
//Gezegen listesindeki gezegen sayısını döndüren metod
int adetGezegenList( GezegenList this) {
    return this ? this->sayi : 0;
}
//Gezegen listesinin yıkıcı metodu
void delete_GezegenList(GezegenList this, Boolean delete_icerik) {
    if (!this) return;
    if (delete_icerik) {
        for (int i = 0; i < this->sayi; ++i) {
            Gezegen gez = this->gezegenler_dizisi[i];
            if (gez && gez->delete_Gezegen) {
                gez->delete_Gezegen(gez);
            }
        }
    }
    free(this->gezegenler_dizisi);
    free(this);
}
//Gezegen listesinin kurucu metodu
GezegenList new_GezegenList(int baslangic_kapasite) {
    GezegenList this = (GezegenList)malloc(sizeof(struct GEZEGEN_LISTESI));
    if (!this) {
        perror("new_GezegenList: Malloc failed");
        exit(EXIT_FAILURE);
    }
    this->sayi = 0;
    this->kapasite = baslangic_kapasite > 0 ? baslangic_kapasite : 5;
    this->gezegenler_dizisi = (Gezegen*)malloc(this->kapasite * sizeof(Gezegen));
    if (!this->gezegenler_dizisi) {
        perror("new_GezegenList: Malloc failed for array");
        free(this);
        exit(EXIT_FAILURE);
    }
    this->ekleGezegenList = &ekleGezegenList;
    this->getirGezegenList = &getirGezegenList;
    this->adetGezegenList = &adetGezegenList;
    this->delete_GezegenList = &delete_GezegenList;
    return this;
}
