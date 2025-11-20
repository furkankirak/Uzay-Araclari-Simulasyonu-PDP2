/**
* @file DosyaOkuma.c
* @description Dosya Okuma işlemlerinin olduğu sınıf benzetimi, Gezegen,UzayAraci ve kisi bilgilerini okuduktan sonra 
* @course 2-A
* @assignment Odev-2
* @date 10.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "DosyaOkuma.h"
#include "KayacGezegen.h"
#include "GazDeviGezegen.h"
#include "BuzDeviGezegen.h"
#include "CuceGezegen.h"
#include "Zaman.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Private metotlar için önden bildirimler
static char* _oku_tumIcerik(DosyaOkuma this, const char* dosyaAdi);
static GezegenList _oku_gezegenler(DosyaOkuma this, const char* dosyaAdi);
static UzayAraciList _oku_araclar(DosyaOkuma this, const char* dosyaAdi, GezegenList gezegenListesi);
static KisiList _oku_kisiler(DosyaOkuma this, const char* dosyaAdi, UzayAraciList aracListesi);
static void _delete_DosyaOkuma(DosyaOkuma this);

// Dosyaokuma için sınıf benzetimi kurucusu
DosyaOkuma new_DosyaOkuma() {
    DosyaOkuma this = (DosyaOkuma)malloc(sizeof(struct DOSYAOKUMA));
    if (!this) {
        perror("new_DosyaOkuma: Bellek ayrılamadı");
        exit(EXIT_FAILURE);
    }

    this->oku_tumIcerik = &_oku_tumIcerik;
    this->oku_gezegenler = &_oku_gezegenler;
    this->oku_araclar = &_oku_araclar;
    this->oku_kisiler = &_oku_kisiler;
    this->delete_DosyaOkuma = &_delete_DosyaOkuma;

    return this;
}

// DosyaOkuma sınıfının yıkıcı metotu
static void _delete_DosyaOkuma(DosyaOkuma this) {
    if (!this) return;
    free(this);
}

// Dosyayı açar boyutunu ayarlar ve içeriğini belleğe okur ve kapatır
static char* _oku_tumIcerik(DosyaOkuma this, const char* dosyaAdi) {
    FILE* dosya = fopen(dosyaAdi, "rb");
    if (!dosya) {
        fprintf(stderr, "_oku_tumIcerik: '%s' dosyasi acilamadi veya bulunamadi.\n", dosyaAdi);
        return NULL;
    }

    fseek(dosya, 0, SEEK_END);
    long uzunluk = ftell(dosya);
    fseek(dosya, 0, SEEK_SET);

    if (uzunluk < 0) {
        fprintf(stderr, "_oku_tumIcerik: '%s' dosyasinin boyutu alinamadi.\n", dosyaAdi);
        fclose(dosya);
        return NULL;
    }
    if (uzunluk == 0) {
        fclose(dosya);
        char* bos_icerik = (char*)malloc(1);
        if(bos_icerik) bos_icerik[0] = '\0';
        else { perror("_oku_tumIcerik (boş dosya): malloc failed"); exit(EXIT_FAILURE); }
        return bos_icerik;
    }

    char* icerik = (char*)malloc(uzunluk + 1);
    if (!icerik) {
        perror("_oku_tumIcerik: Bellek ayrılamadı");
        fclose(dosya);
        exit(EXIT_FAILURE);
    }

    size_t okunan_byte = fread(icerik, 1, uzunluk, dosya);
    if (okunan_byte != (size_t)uzunluk) {
        fprintf(stderr, "_oku_tumIcerik: '%s' dosyasi okunurken beklenmedik durum (okunan: %zu, beklenen: %ld).\n", dosyaAdi, okunan_byte, uzunluk);
        free(icerik);
        fclose(dosya);
        return NULL;
    }

    icerik[uzunluk] = '\0';
    fclose(dosya);
    return icerik;
}

// Dosya formatına göre gezegenleri okur  ve gezegen listesi olarak döndürür. Gezegenin hangi tür olduğuna göre ordan türünü alip oluşturur.
static GezegenList _oku_gezegenler(DosyaOkuma this, const char* dosyaAdi) {
    char* dosya_icerigi_orijinal = this->oku_tumIcerik(this, dosyaAdi);
    if (!dosya_icerigi_orijinal) {
        return NULL;
    }
    char* dosya_icerigi = strdup(dosya_icerigi_orijinal);
    if (!dosya_icerigi) {
        perror("_oku_gezegenler: strdup failed");
        free(dosya_icerigi_orijinal);
        exit(EXIT_FAILURE);
    }
    free(dosya_icerigi_orijinal);


    if (strlen(dosya_icerigi) == 0) {
        free(dosya_icerigi);
        return new_GezegenList(0);
    }

    GezegenList gezegenler = new_GezegenList(5);
    if (!gezegenler) {
        free(dosya_icerigi);
        exit(EXIT_FAILURE);
    }

    char ad[100], tarih_str[20];
    int tur_kodu, gun_saat_degeri;

    char* satir = strtok(dosya_icerigi, "\n\r");
    while (satir != NULL) {
        while (*satir == ' ' || *satir == '\t') satir++;

        if (satir[0] == '#' || strlen(satir) == 0) {
            satir = strtok(NULL, "\n\r");
            continue;
        }

        if (sscanf(satir, "%99[^#]#%d#%d#%19s", ad, &tur_kodu, &gun_saat_degeri, tarih_str) == 4) {
            Zaman baslangic_tarihi = new_ZamanFromString(tarih_str);
            if (!baslangic_tarihi) {
                fprintf(stderr, "_oku_gezegenler: %s icin gecersiz tarih, satir atlaniyor: %s\n", ad, satir);
                satir = strtok(NULL, "\n\r");
                continue;
            }

            Gezegen gez = NULL;
            switch (tur_kodu) {
                case 0: {
                    KayacGezegen kaygez = new_KayacGezegen(ad, gun_saat_degeri, baslangic_tarihi); 
                    gez = kaygez->super;
                    break;}
                case 1: {
                    GazDeviGezegen gazgez = new_GazDeviGezegen(ad, gun_saat_degeri, baslangic_tarihi);
                    gez = gazgez->super;
                     break;}
                case 2: {
                    BuzDeviGezegen buzgez = new_BuzDeviGezegen(ad, gun_saat_degeri, baslangic_tarihi); 
                    gez = buzgez->super;
                    break;}
                case 3: {
                    CuceGezegen cugez = new_CuceGezegen(ad, gun_saat_degeri, baslangic_tarihi); 
                    gez = cugez->super;
                    break;}
                default: fprintf(stderr, "_oku_gezegenler: Bilinmeyen gezegen turu %d (%s icin), satir atlaniyor: %s\n", tur_kodu, ad, satir);
            }

            if (gez) {
                gezegenler->ekleGezegenList(gezegenler, gez);
            }
            if (baslangic_tarihi->delete_Zaman) baslangic_tarihi->delete_Zaman(baslangic_tarihi);

        } else {
            if (strlen(satir) > 0)
                fprintf(stderr, "_oku_gezegenler: Gecersiz satir formati, satir atlaniyor: [%s]\n", satir);
        }
        satir = strtok(NULL, "\n\r");
    }
    free(dosya_icerigi);
    return gezegenler;
}

// Uzay aracı bilgilerini dosyadan okur ve uzay aracı listesi olarak döndürür.
static UzayAraciList _oku_araclar(DosyaOkuma this, const char* dosyaAdi, GezegenList gezegenListesi) {
    char* dosya_icerigi_orijinal = this->oku_tumIcerik(this, dosyaAdi);
    if (!dosya_icerigi_orijinal) {
        return NULL;
    }
    char* dosya_icerigi = strdup(dosya_icerigi_orijinal);
    if (!dosya_icerigi) { perror("_oku_araclar: strdup failed"); free(dosya_icerigi_orijinal); exit(EXIT_FAILURE); }
    free(dosya_icerigi_orijinal);


     if (strlen(dosya_icerigi) == 0) {
        free(dosya_icerigi);
        return new_UzayAraciList(0);
    }

    UzayAraciList araclar = new_UzayAraciList(5);
    if (!araclar) {
        free(dosya_icerigi);
        exit(EXIT_FAILURE);
    }

    char ad_arac[100], cikis_gez_ad[100], varis_gez_ad[100], tarih_str_arac[20];
    int mesafe_arac;

    char* satir = strtok(dosya_icerigi, "\n\r");
    while (satir != NULL) {
        while (*satir == ' ' || *satir == '\t') satir++;
        if (satir[0] == '#' || strlen(satir) == 0) {
            satir = strtok(NULL, "\n\r");
            continue;
        }

        if (sscanf(satir, "%99[^#]#%99[^#]#%99[^#]#%19[^#]#%d",
                   ad_arac, cikis_gez_ad, varis_gez_ad, tarih_str_arac, &mesafe_arac) == 5) {
            Zaman cikis_zamani = new_ZamanFromString(tarih_str_arac);
            if (!cikis_zamani) {
                 fprintf(stderr, "_oku_araclar: %s icin gecersiz cikis tarihi, satir atlaniyor: %s\n", ad_arac, satir);
                 satir = strtok(NULL, "\n\r");
                continue;
            }

            Boolean cikis_gez_var = false, varis_gez_var = false;
            if (gezegenListesi) {
                for (int i = 0; i < gezegenListesi->adetGezegenList(gezegenListesi); ++i) {
                    Gezegen g = gezegenListesi->getirGezegenList(gezegenListesi, i);
                    if (g && g->getGezegenAdi && g->getGezegenAdi(g)) {
                        if (strcmp(g->getGezegenAdi(g), cikis_gez_ad) == 0) cikis_gez_var = true;
                        if (strcmp(g->getGezegenAdi(g), varis_gez_ad) == 0) varis_gez_var = true;
                    }
                     if(cikis_gez_var && varis_gez_var) break;
                }
            } else {
                cikis_gez_var = true; varis_gez_var = true;
            }

            if (!cikis_gez_var) {
                fprintf(stderr, "_oku_araclar: %s araci icin cikis gezegeni '%s' bulunamadi. Satir atlaniyor.\n", ad_arac, cikis_gez_ad);
                if(cikis_zamani->delete_Zaman) cikis_zamani->delete_Zaman(cikis_zamani);
                satir = strtok(NULL, "\n\r");
                continue;
            }
             if (!varis_gez_var) {
                fprintf(stderr, "_oku_araclar: %s araci icin varis gezegeni '%s' bulunamadi. Satir atlaniyor.\n", ad_arac, varis_gez_ad);
                if(cikis_zamani->delete_Zaman) cikis_zamani->delete_Zaman(cikis_zamani);
                satir = strtok(NULL, "\n\r");
                continue;
            }

            UzayAraci arac = new_UzayAraci(ad_arac, cikis_gez_ad, varis_gez_ad, cikis_zamani, mesafe_arac);
            if (arac) {
                araclar->ekleUzayAraciList(araclar, arac);
            }
            if(cikis_zamani->delete_Zaman) cikis_zamani->delete_Zaman(cikis_zamani);
        } else {
            if (strlen(satir) > 0)
                fprintf(stderr, "_oku_araclar: Gecersiz satir formati, satir atlaniyor: [%s]\n", satir);
        }
        satir = strtok(NULL, "\n\r");
    }
    free(dosya_icerigi);
    return araclar;
}
// Kişi bilgilerini dosyadan okur ve kişi listesi olarak döndürür.
static KisiList _oku_kisiler(DosyaOkuma this, const char* dosyaAdi, UzayAraciList aracListesi) {
    char* dosya_icerigi_orijinal = this->oku_tumIcerik(this, dosyaAdi); // Sınıf metodu çağrısı
    if (!dosya_icerigi_orijinal) {
        return NULL;
    }
    char* dosya_icerigi = strdup(dosya_icerigi_orijinal);
    if (!dosya_icerigi) { perror("_oku_kisiler: strdup failed"); free(dosya_icerigi_orijinal); exit(EXIT_FAILURE); }
    free(dosya_icerigi_orijinal);

    if (strlen(dosya_icerigi) == 0) {
        free(dosya_icerigi);
        return new_KisiList(0);
    }

    KisiList kisiler = new_KisiList(10);
     if (!kisiler) {
        free(dosya_icerigi);
        exit(EXIT_FAILURE);
    }

    char isim_kisi[100], arac_adi_kisi[100];
    int yas_kisi;
    double omur_kisi;

    char* satir = strtok(dosya_icerigi, "\n\r");
    while (satir != NULL) {
        while (*satir == ' ' || *satir == '\t') satir++;
        if (satir[0] == '#' || strlen(satir) == 0) {
            satir = strtok(NULL, "\n\r");
            continue;
        }

        if (sscanf(satir, "%99[^#]#%d#%lf#%99s", isim_kisi, &yas_kisi, &omur_kisi, arac_adi_kisi) == 4) {
            UzayAraci bulunan_arac = NULL;
            if (aracListesi) {
                for (int i = 0; i < aracListesi->adetUzayAraciList(aracListesi); ++i) {
                    UzayAraci ua = aracListesi->getirUzayAraciList(aracListesi, i);
                    if (ua && ua->uzayAraciAdi && strcmp(ua->uzayAraciAdi, arac_adi_kisi) == 0) {
                        bulunan_arac = ua;
                        break;
                    }
                }
            }

            if (aracListesi && !bulunan_arac) {
                fprintf(stderr, "_oku_kisiler: %s icin belirtilen arac '%s' bulunamadi. Kisi eklenemedi.\n", isim_kisi, arac_adi_kisi);
                satir = strtok(NULL, "\n\r");
                continue;
            }

            Kisi kisi = new_Kisi(isim_kisi, yas_kisi, omur_kisi, arac_adi_kisi);
            if (kisi) {
                kisiler->ekleKisiList(kisiler, kisi);
                if (bulunan_arac && bulunan_arac->yolcuEkle) {
                    bulunan_arac->yolcuEkle(bulunan_arac, kisi);
                }
            }
        } else {
             if (strlen(satir) > 0)
                fprintf(stderr, "_oku_kisiler: Gecersiz satir formati, satir atlaniyor: [%s]\n", satir);
        }
        satir = strtok(NULL, "\n\r");
    }
    free(dosya_icerigi);
    return kisiler;
}