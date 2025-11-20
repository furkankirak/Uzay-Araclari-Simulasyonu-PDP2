/**
* @file KonsolArayuzu.c
* @description Konsol arayüzü işlemleri için metotları içerir. (OOP Benzetimi)
* @course 2-A
* @assignment Odev-2
* @date 16.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "KonsolArayuzu.h"
#include "Gezegen.h" 
#include "UzayAraci.h" 
#include <stdio.h>
#include <stdlib.h> 
#include <string.h> 

//Ekranı temizleye yarayan fonksiyon
 void _ekraniTemizle(KonsolArayuzu this) {
    #ifdef _WIN32
        system("cls");
    #else
        printf("\033[2J\033[H"); 
        fflush(stdout);
    #endif
}

//Simulasyon durumunu yazdıran fonksiyon
 void _simulasyonDurumunuYazdir(KonsolArayuzu this, GezegenList gezegenler, UzayAraciList uzayAraclari, Zaman evrenselZaman, int adimSayisi) {

printf("\n\n<<Uzay Yolculugu Simulasyonu>>\n\nGezegenler:\n");

if (gezegenler && gezegenler->adetGezegenList(gezegenler) > 0) {
    printf("          "); // İlk sütun için boşluk
    for (int i = 0; i < gezegenler->adetGezegenList(gezegenler); ++i) {
        Gezegen g = gezegenler->getirGezegenList(gezegenler, i);
        const char* gezegenAdi = g && g->getGezegenAdi ? (g->getGezegenAdi(g) ? g->getGezegenAdi(g) : "N/A") : "N/A";
        
        //Düzen için ayarlama formatı
        printf("%-4s%-3s%-4s","---" ,gezegenAdi, "---");
        printf("%-6s", "");
    }
    printf("\n");

    // Tarih satırı
    printf("%-10s", "Tarih");
    for (int i = 0; i < gezegenler->adetGezegenList(gezegenler); ++i) {
        Gezegen g = gezegenler->getirGezegenList(gezegenler, i);
        Zaman z = g && g->getGezegenYerelZamani ? g->getGezegenYerelZamani(g) : NULL;
        char* tarih_str = (z && z->toStringZaman) ? z->toStringZaman(z) : strdup("N/A");
        
        // Saat kısmını kesmek için
        char* boslukPtr = strchr(tarih_str, ' ');
        if (boslukPtr) *boslukPtr = '\0';
        
        printf("%-16s ", tarih_str);
        if (tarih_str && strcmp(tarih_str, "N/A") != 0) free(tarih_str);
    }
    printf("\n");

    // Nüfus satırı
    printf("%-6s", "Nufus");
    for (int i = 0; i < gezegenler->adetGezegenList(gezegenler); ++i) {
        Gezegen g = gezegenler->getirGezegenList(gezegenler, i);
        int nufus = g ? g->nufus : 0;
        
        // Nüfus değerini ortalar
        printf("%10d%-6s ", nufus, "");
    }
    printf("\n");
} else {
    printf("Gosterilecek gezegen yok.\n");
}
    //uzayaraclari için
    printf("\nUzay Araclari:\n");
    printf("%-20s  %-10s  %-15s  %-15s  %-18s  %-15s\n",
       "Arac Adi", "Durum", "Cikis", "Varis", "Kalan Saat ", "Hedefe Varacagi Tarih");

    if (uzayAraclari && uzayAraclari->adetUzayAraciList(uzayAraclari) > 0) {
        for (int i = 0; i < uzayAraclari->adetUzayAraciList(uzayAraclari); ++i) {
            UzayAraci arac = uzayAraclari->getirUzayAraciList(uzayAraclari, i);
            if (!arac) continue;

            char kalan_saat_str[25] = "--";
            char varis_tarih_str[11] = "--";

            if (arac->durum && strcmp(arac->durum, "IMHA") == 0) {
                
            } else if (arac->durum && strcmp(arac->durum, "Bekliyor") == 0) {
                if (arac->toplamMesafeSaat >= 0) {
                     sprintf(kalan_saat_str, "%d", arac->toplamMesafeSaat);
                }
                if (arac->hesaplananHedefeVarisTarihi && arac->hesaplananHedefeVarisTarihi->toStringZaman) {
                    char* temp_varis_str_full = arac->hesaplananHedefeVarisTarihi->toStringZaman(arac->hesaplananHedefeVarisTarihi);
                    if(temp_varis_str_full) {
                        strncpy(varis_tarih_str, temp_varis_str_full, 10);
                        varis_tarih_str[10] = '\0';
                        free(temp_varis_str_full);
                    }
                }
            } else if (arac->durum && strcmp(arac->durum, "Yolda") == 0) {
                 if (arac->hedefeKalanSaat >= 0) {
                    sprintf(kalan_saat_str, "%d", arac->hedefeKalanSaat);
                 }
                if (arac->hesaplananHedefeVarisTarihi && arac->hesaplananHedefeVarisTarihi->toStringZaman) {
                    char* temp_varis_str_full = arac->hesaplananHedefeVarisTarihi->toStringZaman(arac->hesaplananHedefeVarisTarihi);
                    if(temp_varis_str_full) {
                        strncpy(varis_tarih_str, temp_varis_str_full, 10);
                        varis_tarih_str[10] = '\0';
                        free(temp_varis_str_full);
                    }
                }
            } else if (arac->durum && strcmp(arac->durum, "Vardi") == 0) {
                strcpy(kalan_saat_str, "0");
                if (arac->hesaplananHedefeVarisTarihi && arac->hesaplananHedefeVarisTarihi->toStringZaman) {
                     char* temp_varis_str_full = arac->hesaplananHedefeVarisTarihi->toStringZaman(arac->hesaplananHedefeVarisTarihi);
                    if(temp_varis_str_full) {
                        strncpy(varis_tarih_str, temp_varis_str_full, 10);
                        varis_tarih_str[10] = '\0';
                        free(temp_varis_str_full);
                    }
                }
            }
            //uzayaraclari için format
            printf("%-20s  %-10s  %-15s  %-15s  %-18s  %-15s\n",
                arac->uzayAraciAdi ? arac->uzayAraciAdi : "N/A",
                arac->durum ? arac->durum : "N/A",
                arac->cikisGezegeniAdi ? arac->cikisGezegeniAdi : "N/A",
                arac->varisGezegeniAdi ? arac->varisGezegeniAdi : "N/A",
                kalan_saat_str,
                varis_tarih_str);
        }
    } else { 
        printf("Gosterilecek uzay araci yok.\n"); 
    }
    
    // Simulasyon adimi
    printf("\nSimulasyon adimi : %d\n", adimSayisi);
}

// KonsolArayuzu yıkıcı metod
 void delete_KonsolArayuzu(KonsolArayuzu this) {
    if (this) {
        free(this);
    }
}

// KonsolArayuzu kurucu metod
KonsolArayuzu new_KonsolArayuzu() {
    KonsolArayuzu this = (KonsolArayuzu)malloc(sizeof(struct KONSOLARAYUZU));
    if (!this) {
        perror("new_KonsolArayuzu: Malloc failed");
        return NULL; 
    }

    // Fonksiyon işaretçilerini ata
    this->ekraniTemizle = &_ekraniTemizle;
    this->simulasyonDurumunuYazdir = &_simulasyonDurumunuYazdir;
    this->delete_KonsolArayuzu = &delete_KonsolArayuzu;

    return this;
}