/**
* @file GezegenServisi.c
* @description Gezegen servisi, gezegenlerin yerel zamanlarının, nüfuslarının güncellenemsi ve gezegen uzay araci ilişkisini yönetir.
* @assignment Odev-2
* @date 15.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/

#include "GezegenServisi.h"

//Tüm gezegenleri güncelleyen metod
void GezegenServisi_guncelleGezegenler(GezegenList tumGezegenler, UzayAraciList tumAraclar) {
    if (!tumGezegenler) return;

    for (int i = 0; i < tumGezegenler->adetGezegenList(tumGezegenler); ++i) {
        Gezegen gezegen = tumGezegenler->getirGezegenList(tumGezegenler, i);
        if (!gezegen) continue;

        if (gezegen->yerelZamanIlerlet) {
            gezegen->yerelZamanIlerlet(gezegen);
        }
        if (gezegen->nufusGuncelle) {
            gezegen->nufusGuncelle(gezegen, tumAraclar);
        }
    }
}