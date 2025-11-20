/**
* @file KisiList.c
* @description Kişi listesi sınıfı, kişilerin listesini tutar. Liste üzerindeki ekleme, silme, getirme, sayma işlemlerini içerir.
* @course 2-A
* @assignment Odev-2
* @date 15.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "KisiList.h"
#include <stdio.h>
#include <stdlib.h>

//Kişi listesine yeni bir kişi ekleyen metod
void ekleKisiList(KisiList this, Kisi kisi) {
    if (!this) return;
    if (this->sayi >= this->kapasite) {
        this->kapasite = (this->kapasite == 0) ? 10 : this->kapasite * 2;
        Kisi* yeni_kisiler = (Kisi*)realloc(this->kisiler, this->kapasite * sizeof(Kisi));
        if (!yeni_kisiler) {
            perror("KisiList_add_internal: Realloc failed");
            return;
        }
        this->kisiler = yeni_kisiler;
    }
    this->kisiler[this->sayi++] = kisi;
}
//Kişi listesinden belirli bir indexteki kişiyi getiren metod
Kisi getirKisiList( KisiList this, int index) {
    if (!this || index < 0 || index >= this->sayi) return NULL;
    return this->kisiler[index];
}
//Kişi listesindeki kişi sayısını döndüren metod
int adetKisiList( KisiList this) {
    return this ? this->sayi : 0;
}
//Kişi listesini yıkıcı metodu
void delete_KisiList(KisiList this, Boolean delete_icerik) {
    if (!this) return;
    if (delete_icerik) {
        for (int i = 0; i < this->sayi; ++i) {
            if (this->kisiler[i] && this->kisiler[i]->delete_Kisi) { 
                this->kisiler[i]->delete_Kisi(this->kisiler[i]);
            }
        }
    }
    free(this->kisiler);
    free(this);
}
//KişiListesinin kurucu metodu
KisiList new_KisiList(int baslangic_kapasite) {
    KisiList this = (KisiList)malloc(sizeof(struct KISI_LISTESI));
    if (!this) {
        perror("new_KisiList: Malloc failed for list struct");
        exit(EXIT_FAILURE);
    }
    this->sayi = 0;
    this->kapasite = baslangic_kapasite > 0 ? baslangic_kapasite : 10;
    this->kisiler = (Kisi*)malloc(this->kapasite * sizeof(Kisi));
    if (!this->kisiler) {
        perror("new_KisiList: Malloc failed for kisiler array");
        free(this);
        exit(EXIT_FAILURE);
    }
    this->ekleKisiList = &ekleKisiList;
    this->getirKisiList = &getirKisiList;;
    this->adetKisiList = &adetKisiList;
    this->delete_KisiList = &delete_KisiList;
    return this;
}
