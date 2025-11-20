/**
* @file VeriBaslatici.c
* @description Veri başlatıcı sınıfı, verilerin başlatılmasını ve hazırlanmasını sağlar. (OOP Benzetimi)
* @course 2-A
* @assignment Odev-2
* @date 16.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "VeriBaslatici.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>

//Zaman aralığını hesaplayan yardımcı fonksiyonunu içeren dosya
long _hesapla_saat_farki(Zaman baslangicZamani, Zaman bitisZamani, int gezegenGunSuresi) {
    if (!baslangicZamani || !bitisZamani) {
        fprintf(stderr, "_hesapla_saat_farki: Baslangic veya bitis zamani NULL.\n");
        return 0; 
    }
    if (gezegenGunSuresi <= 0) {
        fprintf(stderr, "_hesapla_saat_farki: Gezegen gun suresi pozitif olmalidir.\n");
        return 0; 
    }

    struct tm tm_baslangic = {0};
    tm_baslangic.tm_year = baslangicZamani->yil - 1900;
    tm_baslangic.tm_mon = baslangicZamani->ay - 1;
    tm_baslangic.tm_mday = baslangicZamani->gun;

    struct tm tm_bitis = {0};
    tm_bitis.tm_year = bitisZamani->yil - 1900;
    tm_bitis.tm_mon = bitisZamani->ay - 1;
    tm_bitis.tm_mday = bitisZamani->gun;

    time_t time_baslangic = mktime(&tm_baslangic);
    time_t time_bitis = mktime(&tm_bitis);

    if (time_baslangic == (time_t)-1 || time_bitis == (time_t)-1) {
        fprintf(stderr, "_hesapla_saat_farki: mktime donusum hatasi.\n");
        return 0;
    }
    
    double gun_farki_saniye = difftime(time_bitis, time_baslangic);
    long gun_farki = (long)(gun_farki_saniye / (60 * 60 * 24)); 

    long toplamSaatFarki = gun_farki * gezegenGunSuresi;
    toplamSaatFarki += (long)(bitisZamani->saat - baslangicZamani->saat);
    
    return toplamSaatFarki;
}
// Verilerin başlatılmasını sağlayan fonksiyon
void _baslatVerileri(VeriBaslatici this, GezegenList gezegenler, UzayAraciList uzayAraclari, KisiList tumKisiler) {
    if (!gezegenler || !uzayAraclari) {
        fprintf(stderr, "VeriBaslatici_baslatVerileri: Gezegen veya UzayAraci listesi NULL.\n");
        return;
    }

    for (int i = 0; i < uzayAraclari->adetUzayAraciList(uzayAraclari); ++i) {
        UzayAraci arac = uzayAraclari->getirUzayAraciList(uzayAraclari, i);
        if (!arac) continue;

        Gezegen kalkis_gezegeni = NULL;
        Gezegen varis_gezegeni = NULL;

        for (int j = 0; j < gezegenler->adetGezegenList(gezegenler); ++j) {
            Gezegen g = gezegenler->getirGezegenList(gezegenler, j);
            if (g && g->getGezegenAdi && g->getGezegenAdi(g)) {
                if (arac->cikisGezegeniAdi && strcmp(g->getGezegenAdi(g), arac->cikisGezegeniAdi) == 0) {
                    kalkis_gezegeni = g;
                }
                if (arac->varisGezegeniAdi && strcmp(g->getGezegenAdi(g), arac->varisGezegeniAdi) == 0) {
                    varis_gezegeni = g;
                }
            }
        }

        if (!kalkis_gezegeni || !varis_gezegeni) {
            fprintf(stderr, "UYARI: %s icin kalkis (%s) veya varis (%s) gezegeni bulunamadi. Arac IMHA ediliyor.\n",
                    arac->uzayAraciAdi ? arac->uzayAraciAdi : "Bilinmeyen", 
                    arac->cikisGezegeniAdi ? arac->cikisGezegeniAdi : "NULL", 
                    arac->varisGezegeniAdi ? arac->varisGezegeniAdi : "NULL");
            free(arac->durum);
            arac->durum = strdup("IMHA");
            if(!arac->durum) {perror("VeriBaslatici: strdup IMHA failed"); exit(EXIT_FAILURE);}
            if(arac->hesaplananHedefeVarisTarihi && arac->hesaplananHedefeVarisTarihi->delete_Zaman) {
                arac->hesaplananHedefeVarisTarihi->delete_Zaman(arac->hesaplananHedefeVarisTarihi);
            }
            arac->hesaplananHedefeVarisTarihi = NULL;
            arac->hedefeKalanSaat = 0;
            continue;
        }
        
        free(arac->mevcutKonumGezegenAdi); 
        arac->mevcutKonumGezegenAdi = (kalkis_gezegeni->getGezegenAdi && kalkis_gezegeni->getGezegenAdi(kalkis_gezegeni)) 
                                    ? strdup(kalkis_gezegeni->getGezegenAdi(kalkis_gezegeni)) 
                                    : NULL;
        if(kalkis_gezegeni->getGezegenAdi && kalkis_gezegeni->getGezegenAdi(kalkis_gezegeni) && !arac->mevcutKonumGezegenAdi) {
            perror("VeriBaslatici: strdup mevcutKonumGezegenAdi failed"); exit(EXIT_FAILURE);
        }

        Zaman kalkis_gez_bas_zaman = kalkis_gezegeni->getGezegenYerelZamani ? kalkis_gezegeni->getGezegenYerelZamani(kalkis_gezegeni) : NULL;
        Zaman arac_kalkis_prog_zaman = arac->cikisTarihi; 

        if (!kalkis_gez_bas_zaman || !arac_kalkis_prog_zaman) {
             fprintf(stderr, "UYARI: %s icin zaman bilgileri eksik. Hesaplamalar atlanıyor.\n", arac->uzayAraciAdi ? arac->uzayAraciAdi: "Bilinmeyen");
             continue;
        }

        long kalkisa_kadar_saat_kalkis_gez_birimi = _hesapla_saat_farki(
            kalkis_gez_bas_zaman, arac_kalkis_prog_zaman, kalkis_gezegeni->gunKacSaat
        );
        
        long bekleme_suresi_pozitif = (kalkisa_kadar_saat_kalkis_gez_birimi > 0) ? kalkisa_kadar_saat_kalkis_gez_birimi : 0;
        long toplam_sure_eklenecek_varis_gez_birimi = bekleme_suresi_pozitif + arac->toplamMesafeSaat;

        Zaman varis_gez_bas_zaman = varis_gezegeni->getGezegenYerelZamani ? varis_gezegeni->getGezegenYerelZamani(varis_gezegeni) : NULL;
        
        if (arac->hesaplananHedefeVarisTarihi && arac->hesaplananHedefeVarisTarihi->delete_Zaman) {
            arac->hesaplananHedefeVarisTarihi->delete_Zaman(arac->hesaplananHedefeVarisTarihi);
        }
        arac->hesaplananHedefeVarisTarihi = NULL; 
        if (varis_gez_bas_zaman && varis_gez_bas_zaman->ilerlet) {
             arac->hesaplananHedefeVarisTarihi = varis_gez_bas_zaman->ilerlet(varis_gez_bas_zaman, 
                                                                        toplam_sure_eklenecek_varis_gez_birimi, 
                                                                        varis_gezegeni->gunKacSaat);
        } else {
            fprintf(stderr, "UYARI: %s icin varis gezegeni (%s) zaman bilgisi veya ilerlet metodu eksik.\n", 
                    arac->uzayAraciAdi ? arac->uzayAraciAdi : "Bilinmeyen", 
                    varis_gezegeni->getGezegenAdi ? varis_gezegeni->getGezegenAdi(varis_gezegeni) : "Bilinmeyen Gezegen");
        }

        if (kalkis_gez_bas_zaman->compareTo(kalkis_gez_bas_zaman, arac_kalkis_prog_zaman) >= 0) {
            long yolda_gecen_sure_kalkis_gez_birimi = _hesapla_saat_farki(
                arac_kalkis_prog_zaman, kalkis_gez_bas_zaman, kalkis_gezegeni->gunKacSaat
            );
            long kalan_mesafe = arac->toplamMesafeSaat - yolda_gecen_sure_kalkis_gez_birimi;
            arac->hedefeKalanSaat = (kalan_mesafe > 0) ? (int)kalan_mesafe : 0;

            free(arac->durum);
            if (arac->hedefeKalanSaat == 0) {
                arac->durum = strdup("Vardi"); 
                if(!arac->durum) {perror("VeriBaslatici: strdup Vardi failed"); exit(EXIT_FAILURE);}
                free(arac->mevcutKonumGezegenAdi);
                arac->mevcutKonumGezegenAdi = (varis_gezegeni->getGezegenAdi && varis_gezegeni->getGezegenAdi(varis_gezegeni)) 
                                            ? strdup(varis_gezegeni->getGezegenAdi(varis_gezegeni)) 
                                            : NULL;
                if(varis_gezegeni->getGezegenAdi && varis_gezegeni->getGezegenAdi(varis_gezegeni) && !arac->mevcutKonumGezegenAdi) {
                    perror("VeriBaslatici: strdup mevcutKonumGezegenAdi (Vardi) failed"); exit(EXIT_FAILURE);
                }
            } else {
                arac->durum = strdup("Yolda"); 
                if(!arac->durum) {perror("VeriBaslatici: strdup Yolda failed"); exit(EXIT_FAILURE);}
                free(arac->mevcutKonumGezegenAdi);
                arac->mevcutKonumGezegenAdi = NULL; 
            }
        } else {
            free(arac->durum);
            arac->durum = strdup("Bekliyor"); 
            if(!arac->durum) {perror("VeriBaslatici: strdup Bekliyor failed"); exit(EXIT_FAILURE);}
            arac->hedefeKalanSaat = arac->toplamMesafeSaat;
        }

        if (arac->yolcular && arac->yolcular->adetKisiList(arac->yolcular) == 0 && strcmp(arac->durum, "Vardi") != 0) {
            free(arac->durum);
            arac->durum = strdup("IMHA");
            if(!arac->durum) {perror("VeriBaslatici: strdup IMHA (yolcusuz) failed"); exit(EXIT_FAILURE);}
            if(arac->hesaplananHedefeVarisTarihi && arac->hesaplananHedefeVarisTarihi->delete_Zaman) {
                 arac->hesaplananHedefeVarisTarihi->delete_Zaman(arac->hesaplananHedefeVarisTarihi);
            }
            arac->hesaplananHedefeVarisTarihi = NULL;
            arac->hedefeKalanSaat = 0;
        }
    }
}
// En erken evrensel başlangıcı bulan fonksiyon
Zaman _bulEnErkenEvrenselBaslangic(VeriBaslatici this, GezegenList gezegenler) {
    if (!gezegenler || gezegenler->adetGezegenList(gezegenler) == 0) {
        fprintf(stderr, "VeriBaslatici_bulEnErkenEvrenselBaslangic: Gezegen listesi bos veya NULL.\n");
        return new_Zaman(2025, 1, 1, 0); 
    }
    
    Zaman en_erken_kopya = NULL;
    Gezegen ilk_gezegen = gezegenler->getirGezegenList(gezegenler, 0);
    if (!ilk_gezegen) {
         fprintf(stderr, "VeriBaslatici_bulEnErkenEvrenselBaslangic: Ilk gezegen NULL.\n");
         return new_Zaman(2025, 1, 1, 0);
    }
    Zaman ilk_gezegen_zamani = ilk_gezegen->getGezegenYerelZamani ? ilk_gezegen->getGezegenYerelZamani(ilk_gezegen) : NULL;

    if (ilk_gezegen_zamani && ilk_gezegen_zamani->klon) {
        en_erken_kopya = ilk_gezegen_zamani->klon(ilk_gezegen_zamani);
    }
    if (!en_erken_kopya) {
        fprintf(stderr, "VeriBaslatici_bulEnErkenEvrenselBaslangic: Ilk gezegen zamani klonlanamadi.\n");
        return new_Zaman(2025,1,1,0); 
    }

    for (int i = 1; i < gezegenler->adetGezegenList(gezegenler); ++i) {
        Gezegen g = gezegenler->getirGezegenList(gezegenler, i);
        if (!g) continue;
        Zaman mevcut_zaman = g->getGezegenYerelZamani ? g->getGezegenYerelZamani(g) : NULL;
        if (mevcut_zaman && mevcut_zaman->compareTo && en_erken_kopya->compareTo(mevcut_zaman, en_erken_kopya) < 0) {
             if (en_erken_kopya->delete_Zaman) en_erken_kopya->delete_Zaman(en_erken_kopya); 
             en_erken_kopya = mevcut_zaman->klon ? mevcut_zaman->klon(mevcut_zaman) : NULL; 
            if (!en_erken_kopya) {
                fprintf(stderr, "VeriBaslatici_bulEnErkenEvrenselBaslangic: Gezegen zamani klonlanamadi (dongu ici).\n");
                return new_Zaman(2025,1,1,0);
            }
        }
    }
    return en_erken_kopya;
}
// VeriBaslatici yıkıcı metodu
void delete_VeriBaslatici(VeriBaslatici this) {
    if (this) {
        free(this);
    }
}
// VeriBaslatici kurucu metodu
VeriBaslatici new_VeriBaslatici() {
    VeriBaslatici this = (VeriBaslatici)malloc(sizeof(struct VERIBASLATICI));
    if (!this) {
        perror("new_VeriBaslatici: Malloc failed");
        exit(EXIT_FAILURE);
    }

    this->baslatVerileri = &_baslatVerileri;
    this->bulEnErkenEvrenselBaslangic = &_bulEnErkenEvrenselBaslangic;
    this->delete_VeriBaslatici = &delete_VeriBaslatici;

    return this;
}