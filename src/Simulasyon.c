/**
 * @file Simulasyon.c
 * @description Simulasyon sınıfı, simulasyonun dongusunun bulunduğu sınıf
 * @course 2-A
 * @assignment Odev-2
 * @date 10.05.2025
 * @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
 */

#include "Simulasyon.h"
#include "DosyaOkuma.h"
#include "VeriBaslatici.h"
#include "KisiServisi.h"
#include "GezegenServisi.h"
#include "UzayAraciServisi.h"
#include "KonsolArayuzu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Dosya okuma işlemlerini yapan simulasyona hazırlık yapan fonksiyon
Boolean veriYukle(Simulasyon this) {
    if (!this) return false;

    DosyaOkuma dosyaOkuyucu = new_DosyaOkuma();
    if (!dosyaOkuyucu) {
        (stderr, "HATA: DosyaOkuma nesnesi olusturulamadi.\n"); fflush(stderr);
        return false;
    }

    this->gezegenler = dosyaOkuyucu->oku_gezegenler(dosyaOkuyucu, "Gezegenler.txt");
    if (!this->gezegenler) {
        (stderr, "HATA: Gezegenler yuklenemedi.\n"); fflush(stderr);
        dosyaOkuyucu->delete_DosyaOkuma(dosyaOkuyucu); // dosyaOkuyucu'yu temizle
        return false;
    }
    if (!this->gezegenler->adetGezegenList) {
        (stderr, "HATA: this->gezegenler->adetGezegenList fonksiyon işaretçisi NULL!\n"); fflush(stderr);
        if (this->gezegenler->delete_GezegenList) this->gezegenler->delete_GezegenList(this->gezegenler, false);
        this->gezegenler = NULL;
        dosyaOkuyucu->delete_DosyaOkuma(dosyaOkuyucu);
        return false;
    }
    if (this->gezegenler->adetGezegenList(this->gezegenler) == 0) {
        (stderr, "UYARI: Hic gezegen bulunamadi.\n"); fflush(stderr);
    }

    this->uzayAraclari = dosyaOkuyucu->oku_araclar(dosyaOkuyucu, "Araclar.txt", this->gezegenler);
    if (!this->uzayAraclari) {
        (stderr, "HATA: Uzay araclari yuklenemedi.\n"); fflush(stderr);
        // Önceden yüklenen gezegenleri temizle
        if(this->gezegenler && this->gezegenler->delete_GezegenList) this->gezegenler->delete_GezegenList(this->gezegenler, true);
        this->gezegenler = NULL;
        dosyaOkuyucu->delete_DosyaOkuma(dosyaOkuyucu);
        return false;
    }
    if (!this->uzayAraclari->adetUzayAraciList) {
        (stderr, "HATA: this->uzayAraclari->adetUzayAraciList fonksiyon işaretçisi NULL!\n"); fflush(stderr);
        if (this->uzayAraclari->delete_UzayAraciList) this->uzayAraclari->delete_UzayAraciList(this->uzayAraclari, false);
        this->uzayAraclari = NULL;
        // Önceden yüklenen gezegenleri temizle
        if(this->gezegenler && this->gezegenler->delete_GezegenList) this->gezegenler->delete_GezegenList(this->gezegenler, true);
        this->gezegenler = NULL;
        dosyaOkuyucu->delete_DosyaOkuma(dosyaOkuyucu);
        return false;
    }

    this->tumKisiler = dosyaOkuyucu->oku_kisiler(dosyaOkuyucu, "Kisiler.txt", this->uzayAraclari);
    if (!this->tumKisiler) {
        (stderr, "HATA: Kisiler yuklenemedi.\n"); fflush(stderr);
        // Önceden yüklenenleri temizle
        if(this->gezegenler && this->gezegenler->delete_GezegenList) this->gezegenler->delete_GezegenList(this->gezegenler, true);
        this->gezegenler = NULL;
        if(this->uzayAraclari && this->uzayAraclari->delete_UzayAraciList) this->uzayAraclari->delete_UzayAraciList(this->uzayAraclari, true);
        this->uzayAraclari = NULL;
        dosyaOkuyucu->delete_DosyaOkuma(dosyaOkuyucu);
        return false;
    }
    if (!this->tumKisiler->adetKisiList) {
        (stderr, "HATA: this->tumKisiler->adetKisiList fonksiyon işaretçisi NULL!\n"); fflush(stderr);
        if (this->tumKisiler->delete_KisiList) this->tumKisiler->delete_KisiList(this->tumKisiler, false);
        this->tumKisiler = NULL;
        // Önceden yüklenenleri temizle
        if(this->gezegenler && this->gezegenler->delete_GezegenList) this->gezegenler->delete_GezegenList(this->gezegenler, true);
        this->gezegenler = NULL;
        if(this->uzayAraclari && this->uzayAraclari->delete_UzayAraciList) this->uzayAraclari->delete_UzayAraciList(this->uzayAraclari, true);
        this->uzayAraclari = NULL;
        dosyaOkuyucu->delete_DosyaOkuma(dosyaOkuyucu);
        return false;
    }

    // Dosya okuyucu ile işimiz bitti, kaynakları serbest bırakalım.
    dosyaOkuyucu->delete_DosyaOkuma(dosyaOkuyucu);
    dosyaOkuyucu = NULL;
    //Verileri baslatalim
    VeriBaslatici veriBaslatici = new_VeriBaslatici();
    if (!veriBaslatici) {
        (stderr, "HATA: VeriBaslatici nesnesi olusturulamadi.\n"); fflush(stderr);
        return false;
    }

    veriBaslatici->baslatVerileri(veriBaslatici, this->gezegenler, this->uzayAraclari, this->tumKisiler);

    this->evrenselZaman = veriBaslatici->bulEnErkenEvrenselBaslangic(veriBaslatici, this->gezegenler);
    if (!this->evrenselZaman) {
        (stderr, "HATA: Evrensel baslangic zamani belirlenemedi.\n"); fflush(stderr);
        // Yüklenmiş listeleri temizle
        if(this->gezegenler && this->gezegenler->delete_GezegenList) this->gezegenler->delete_GezegenList(this->gezegenler, true);
        if(this->uzayAraclari && this->uzayAraclari->delete_UzayAraciList) this->uzayAraclari->delete_UzayAraciList(this->uzayAraclari, true);
        if(this->tumKisiler && this->tumKisiler->delete_KisiList) this->tumKisiler->delete_KisiList(this->tumKisiler, true); // Kisiler de silinmeli
        this->gezegenler = NULL; this->uzayAraclari = NULL; this->tumKisiler = NULL;
        return false;
    }
    veriBaslatici->delete_VeriBaslatici(veriBaslatici);
    veriBaslatici = NULL;

    return true;
}
// Simulasyon sınıfı kurucu metodu
Simulasyon new_Simulasyon() {
    Simulasyon this = (Simulasyon)malloc(sizeof(struct SIMULASYON));
    if (!this) {
        perror("Simulasyon_new: Malloc failed"); fflush(stderr);
        return NULL;
    }

    this->gezegenler = NULL;
    this->uzayAraclari = NULL;
    this->tumKisiler = NULL;
    this->evrenselZaman = NULL;
    this->simulasyonDevamEdiyor = false;
    this->adimSayisi = 0;

    this->delete_Simulasyon = &delete_Simulasyon;
    this->adimAt = &adimAt;
    this->calistir = &calistir;
    this->veriYukle = &veriYukle;

    return this;
}
// Simulasyon nesnesi yıkıcı metodu
void delete_Simulasyon(Simulasyon this) {
    if (!this) return;

    if (this->evrenselZaman) {
        if (this->evrenselZaman->delete_Zaman) {
            this->evrenselZaman->delete_Zaman(this->evrenselZaman);
        } else {
            (stderr, "UYARI: evrenselZaman->delete_Zaman NULL! Zaman serbest birakilamadi.\n"); fflush(stderr);
        }
        this->evrenselZaman = NULL;
    }

    if (this->gezegenler) {
        if (this->gezegenler->delete_GezegenList) {
            this->gezegenler->delete_GezegenList(this->gezegenler, true);
        } else {
            (stderr, "UYARI: gezegenler->delete_GezegenList NULL! Liste serbest birakilamadi.\n"); fflush(stderr);
        }
        this->gezegenler = NULL;
    }

    if (this->uzayAraclari) {
        if (this->uzayAraclari->delete_UzayAraciList) {
            this->uzayAraclari->delete_UzayAraciList(this->uzayAraclari, true);
        } else {
            (stderr, "UYARI: uzayAraclari->delete_UzayAraciList NULL! Liste serbest birakilamadi.\n"); fflush(stderr);
        }
        this->uzayAraclari = NULL;
    }

    if (this->tumKisiler) {
        if (this->tumKisiler->delete_KisiList) {
            this->tumKisiler->delete_KisiList(this->tumKisiler, true);
        } else {
            (stderr, "UYARI: tumKisiler->delete_KisiList NULL! Liste serbest birakilamadi.\n"); fflush(stderr);
        }
        this->tumKisiler = NULL;
    }

    free(this);
}
// Simulasyon adımını ilerleten fonksiyon
Boolean adimAt(Simulasyon this) {
    if (!this || !this->simulasyonDevamEdiyor) {
        if(this) this->simulasyonDevamEdiyor = false;
        return false;
    }

    this->adimSayisi++;

    if (this->evrenselZaman && this->evrenselZaman->standartSaatIlerlet) {
        this->evrenselZaman->standartSaatIlerlet(this->evrenselZaman);
    } else if (this->evrenselZaman) {
        (stderr, "UYARI: evrenselZaman->standartSaatIlerlet NULL adimAt içinde!\n"); fflush(stderr);
    }

    GezegenServisi_guncelleGezegenler(this->gezegenler, this->uzayAraclari);
    KisiServisi_guncelleKisiler(this->tumKisiler, this->uzayAraclari, this->gezegenler);
    UzayAraciServisi_guncelleUzayAraclari(this->uzayAraclari, this->gezegenler, this->evrenselZaman);
    
    KonsolArayuzu konsolArayuzu = new_KonsolArayuzu();
    if (!konsolArayuzu) {
        (stderr, "HATA: KonsolArayuzu nesnesi olusturulamadi.\n"); fflush(stderr);
        return false;
    }
    konsolArayuzu->ekraniTemizle(konsolArayuzu);
    konsolArayuzu->simulasyonDurumunuYazdir(konsolArayuzu, this->gezegenler, this->uzayAraclari, this->evrenselZaman, this->adimSayisi);

    this->simulasyonDevamEdiyor = false;
    if (this->uzayAraclari && this->uzayAraclari->adetUzayAraciList && this->uzayAraclari->getirUzayAraciList) {
        for (int i = 0; i < this->uzayAraclari->adetUzayAraciList(this->uzayAraclari); ++i) {
            UzayAraci arac = this->uzayAraclari->getirUzayAraciList(this->uzayAraclari, i);
            if (arac && arac->durum && strcmp(arac->durum, "Vardi") != 0 && strcmp(arac->durum, "IMHA") != 0) {
                this->simulasyonDevamEdiyor = true;
                break;
            }
        }
    } else if (this->uzayAraclari) {
        (stderr, "UYARI: uzayAraclari listesinin adet veya getir metotlari NULL adimAt içinde!\n"); fflush(stderr);
    }
    konsolArayuzu->delete_KonsolArayuzu(konsolArayuzu);
    return this->simulasyonDevamEdiyor;
}
// Simulasyonu başlatan fonksiyon start butonu
void calistir(Simulasyon this) {
    if (!this) return;

    if (!veriYukle(this)) {
        (stderr, "HATA: Simülasyon verileri yüklenemedi. Çaliştirma iptal edildi.\n"); fflush(stderr);
        return;
    }

    this->simulasyonDevamEdiyor = true; // veriYukle başarılıysa ve araçlar varsa devam edebilir.
    // Adım at döngüsünden önce başlangıç durumunu kontrol et
    if (this->uzayAraclari && this->uzayAraclari->adetUzayAraciList && this->uzayAraclari->getirUzayAraciList) {
        Boolean enAzBirAracHareketHalindeVeyaBeklemede = false;
        for (int i = 0; i < this->uzayAraclari->adetUzayAraciList(this->uzayAraclari); ++i) {
            UzayAraci arac = this->uzayAraclari->getirUzayAraciList(this->uzayAraclari, i);
            if (arac && arac->durum && strcmp(arac->durum, "Vardi") != 0 && strcmp(arac->durum, "IMHA") != 0) {
                enAzBirAracHareketHalindeVeyaBeklemede = true;
                break;
            }
        }
        if (!enAzBirAracHareketHalindeVeyaBeklemede) {
            this->simulasyonDevamEdiyor = false;
        }
    } else {
         this->simulasyonDevamEdiyor = false; // Hiç araç yoksa simülasyon başlamaz/devam etmez
    }
    
    this->adimSayisi = 0; // Başlangıçta adım sayısı 0
    KonsolArayuzu konsolArayuzu = new_KonsolArayuzu();
    if (!konsolArayuzu) {
        (stderr, "HATA: KonsolArayuzu nesnesi olusturulamadi.\n"); fflush(stderr);
        return;
    }
    konsolArayuzu->ekraniTemizle(konsolArayuzu);
    konsolArayuzu->simulasyonDurumunuYazdir(konsolArayuzu, this->gezegenler, this->uzayAraclari, this->evrenselZaman, this->adimSayisi);
    
    while (this->adimAt ? this->adimAt(this) : adimAt(this)) {
        // Döngü içeriği adimAt içinde
    }
    //son durumları guncelle
    GezegenServisi_guncelleGezegenler(this->gezegenler, this->uzayAraclari);
    KisiServisi_guncelleKisiler(this->tumKisiler, this->uzayAraclari, this->gezegenler);
    UzayAraciServisi_guncelleUzayAraclari(this->uzayAraclari, this->gezegenler, this->evrenselZaman);
    //son durumları yazdır
    konsolArayuzu->ekraniTemizle(konsolArayuzu);
    konsolArayuzu->simulasyonDurumunuYazdir(konsolArayuzu, this->gezegenler, this->uzayAraclari, this->evrenselZaman, this->adimSayisi);
    konsolArayuzu->delete_KonsolArayuzu(konsolArayuzu);
    //simulasyon bitti
    printf("\n--- SIMULASYON TAMAMLANDI (Adim: %d) ---\n", this->adimSayisi); fflush(stdout);
}