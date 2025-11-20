/**
* @file KisiServisi.c
* @description KisiServisi yardımcısı, kişilerin yaşlanma süreçlerini yönetir, kişi-uzay aracı etkileşimlerinin yönetimi, kişi-gezegen etkileşimlerinin yönetimini sağlar
* @course 2-A
* @assignment Odev-2
* @date 15.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/

#include "KisiServisi.h"
#include "UzayAraci.h"
#include "Gezegen.h"
#include <string.h>
#include <stdio.h>

//Tüm kişileri güncelleyen metod
void KisiServisi_guncelleKisiler(KisiList tumKisiler, UzayAraciList tumAraclar, GezegenList tumGezegenler) {
    if (!tumKisiler || !tumAraclar) return;

    for (int i = 0; i < tumKisiler->adetKisiList(tumKisiler); ++i) {
        Kisi kisi = tumKisiler->getirKisiList(tumKisiler, i);
        if (!kisi || !kisi->hayattaMi) continue;

        UzayAraci bulundugu_arac = NULL;
        if (kisi->bulunduguUzayAraciAdi) {
            for (int j = 0; j < tumAraclar->adetUzayAraciList(tumAraclar); ++j) {
                UzayAraci ua = tumAraclar->getirUzayAraciList(tumAraclar, j);
                if (ua && ua->uzayAraciAdi && strcmp(ua->uzayAraciAdi, kisi->bulunduguUzayAraciAdi) == 0) {
                    bulundugu_arac = ua;
                    break;
                }
            }
        }

        if (bulundugu_arac && bulundugu_arac->durum) {
            if (strcmp(bulundugu_arac->durum, "IMHA") == 0) {
                continue;
            }

            double aging_factor = 1.0; // Varsayılan: Yolda veya gezegen bulunamazsa

            if (strcmp(bulundugu_arac->durum, "Bekliyor") == 0 || strcmp(bulundugu_arac->durum, "Vardi") == 0) {
                if (bulundugu_arac->mevcutKonumGezegenAdi) {
                    Gezegen konum_gezegeni = NULL;
                    if (tumGezegenler) {
                         for(int k=0; k < tumGezegenler->adetGezegenList(tumGezegenler); ++k) {
                            Gezegen g = tumGezegenler->getirGezegenList(tumGezegenler, k);
                            if (g && g->getGezegenAdi && g->getGezegenAdi(g) &&
                                strcmp(g->getGezegenAdi(g), bulundugu_arac->mevcutKonumGezegenAdi) == 0) {
                                konum_gezegeni = g;
                                break;
                            }
                        }
                    }
                    if (konum_gezegeni) {
                        aging_factor = konum_gezegeni->yaslanmaCarpani;
                    } else {
                    }
                } else {
                }
            }
            if (kisi->omurAzalt) {
                kisi->omurAzalt(kisi, aging_factor);
            }
        }
    }
}