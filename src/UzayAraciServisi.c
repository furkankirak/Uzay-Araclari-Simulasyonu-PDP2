/**
* @file UzayAraciServisi.c
* @description Uzay aracı servisi sınıfı, uzay aracılarının listesini tutar. Liste üzerindeki ekleme, silme, getirme, sayma işlemlerini içerir.
* @course 2-A
* @assignment Odev-2
* @date 15.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "UzayAraciServisi.h"
#include "UzayAraci.h" 
#include "Gezegen.h"   
#include "Kisi.h"      
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
//Tüm uzay aracılarını güncelleyen metod
void UzayAraciServisi_guncelleUzayAraclari(UzayAraciList tumAraclar, GezegenList tumGezegenler, Zaman mevcutEvrenselZaman) {
    if (!tumAraclar || !tumGezegenler) return;

    for (int i = 0; i < tumAraclar->adetUzayAraciList(tumAraclar); ++i) {
        UzayAraci arac = tumAraclar->getirUzayAraciList(tumAraclar, i);
        if (!arac || !arac->durum) continue; 

        if (arac->durumGuncelle) { 
            arac->durumGuncelle(arac);
        }
        
        if (strcmp(arac->durum, "IMHA") == 0 || strcmp(arac->durum, "Vardi") == 0) {
            continue;
        }

        if (strcmp(arac->durum, "Bekliyor") == 0) {
            Gezegen kalkis_gezegeni = NULL;
            if (arac->mevcutKonumGezegenAdi) { 
                 for(int j=0; j < tumGezegenler->adetGezegenList(tumGezegenler); ++j) {
                    Gezegen g = tumGezegenler->getirGezegenList(tumGezegenler, j);
                    if (g && g->getGezegenAdi && g->getGezegenAdi(g) && 
                        strcmp(g->getGezegenAdi(g), arac->mevcutKonumGezegenAdi) == 0) {
                        kalkis_gezegeni = g;
                        break;
                    }
                }
            }

            Zaman gezegen_zamani = kalkis_gezegeni && kalkis_gezegeni->getGezegenYerelZamani ? kalkis_gezegeni->getGezegenYerelZamani(kalkis_gezegeni) : NULL;

            if (kalkis_gezegeni && gezegen_zamani && arac->cikisTarihi && gezegen_zamani->compareTo) {
                if (gezegen_zamani->compareTo(gezegen_zamani, arac->cikisTarihi) >= 0) {
                    free(arac->durum);
                    arac->durum = strdup("Yolda");
                    if(!arac->durum) {perror("UzayAraciServisi: strdup Yolda failed"); exit(EXIT_FAILURE);}
                    free(arac->mevcutKonumGezegenAdi);
                    arac->mevcutKonumGezegenAdi = NULL; 
                    char* kalkis_zamani_str = gezegen_zamani->toStringZaman ? gezegen_zamani->toStringZaman(gezegen_zamani) : strdup("N/A");
                    if(strcmp(kalkis_zamani_str, "N/A") !=0) free(kalkis_zamani_str);
                }
            } else {
                (stderr, "HATA: %s Bekliyor ama kalkis gezegeni veya zaman bilgileri eksik!\n", arac->uzayAraciAdi ? arac->uzayAraciAdi : "Bilinmeyen");
                free(arac->durum);
                arac->durum = strdup("IMHA");
                 if(!arac->durum) {perror("UzayAraciServisi: strdup IMHA (kalkış) failed"); exit(EXIT_FAILURE);}
            }
        }
        else if (strcmp(arac->durum, "Yolda") == 0) {
            if (arac->hareketEt) {
                arac->hareketEt(arac);
            }

            if (arac->hedefeKalanSaat <= 0) {
                arac->hedefeKalanSaat = 0;
                free(arac->durum);
                arac->durum = strdup("Vardi");
                if(!arac->durum) {perror("UzayAraciServisi: strdup Vardi failed"); exit(EXIT_FAILURE);}
                
                Gezegen varis_gezegeni = NULL;
                if (arac->varisGezegeniAdi) {
                    for(int j=0; j < tumGezegenler->adetGezegenList(tumGezegenler); ++j) {
                        Gezegen g = tumGezegenler->getirGezegenList(tumGezegenler, j);
                        if (g && g->getGezegenAdi && g->getGezegenAdi(g) && 
                            strcmp(g->getGezegenAdi(g), arac->varisGezegeniAdi) == 0) {
                            varis_gezegeni = g;
                            break;
                        }
                    }
                }
                Zaman varis_gezegen_zamani = varis_gezegeni && varis_gezegeni->getGezegenYerelZamani ? varis_gezegeni->getGezegenYerelZamani(varis_gezegeni) : NULL;

                if (varis_gezegeni && varis_gezegen_zamani) {
                    free(arac->mevcutKonumGezegenAdi);
                    arac->mevcutKonumGezegenAdi = varis_gezegeni->getGezegenAdi ? strdup(varis_gezegeni->getGezegenAdi(varis_gezegeni)) : NULL;
                    if(varis_gezegeni->getGezegenAdi && !arac->mevcutKonumGezegenAdi) {perror("UzayAraciServisi: strdup mevcutKonum (Vardi) failed"); exit(EXIT_FAILURE);}

                    char* varis_zamani_str = varis_gezegen_zamani->toStringZaman ? varis_gezegen_zamani->toStringZaman(varis_gezegen_zamani) : strdup("N/A");
                     if(strcmp(varis_zamani_str, "N/A") !=0) free(varis_zamani_str);
                } else {
                    (stderr, "HATA: %s icin varis gezegeni '%s' bulunamadi veya zaman bilgisi eksik! Arac IMHA edildi.\n",
                            arac->uzayAraciAdi ? arac->uzayAraciAdi : "Bilinmeyen", 
                            arac->varisGezegeniAdi ? arac->varisGezegeniAdi : "NULL");
                    free(arac->durum);
                    arac->durum = strdup("IMHA");
                    if(!arac->durum) {perror("UzayAraciServisi: strdup IMHA (varis) failed"); exit(EXIT_FAILURE);}
                }
            }
        }
    }
}
