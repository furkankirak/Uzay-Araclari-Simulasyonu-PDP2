/**
* @file Zaman.c
* @description Zaman sınıfı, zamanının yönetimini sağlar.
* @course 2-A
* @assignment Odev-2
* @date 10.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/
#include "Zaman.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> 
//Gezegenin kendi gün uzunluğuna göre zamanı ilerleten metod
void saatIlerlet(Zaman this, int gezegenGunSuresi) {
    if (!this) return;
    this->saat++;
    if (this->saat >= gezegenGunSuresi) {
        this->saat = 0;
        
        struct tm t = {0};
        t.tm_year = this->yil - 1900;
        t.tm_mon = this->ay - 1;
        t.tm_mday = this->gun;
        t.tm_mday++; 
        mktime(&t); 

        this->gun = t.tm_mday;
        this->ay = t.tm_mon + 1;
        this->yil = t.tm_year + 1900;
    }
}
//Standart 24 saatlik güne göre zamanı ilerleten metod
void standartSaatIlerlet(Zaman this) {
    if (!this) return;
    this->saat++;
    if (this->saat >= 24) { 
        this->saat = 0;
        
        struct tm t = {0};
        t.tm_year = this->yil - 1900;
        t.tm_mon = this->ay - 1;
        t.tm_mday = this->gun;
        t.tm_mday++; 
        mktime(&t); 

        this->gun = t.tm_mday;
        this->ay = t.tm_mon + 1;
        this->yil = t.tm_year + 1900;
    }
}
//Zamanı belirtilen saat miktarı kadar ilerleten metod
Zaman ilerlet(Zaman this, long saatMiktari, int gezegenGunKacSaat) {
    if (!this || gezegenGunKacSaat <= 0) return NULL;
    if (saatMiktari < 0 && this->klon) return this->klon(this); 
    if (saatMiktari == 0 && this->klon) return this->klon(this);

    long toplamYeniSaat = (long)this->saat + saatMiktari;
    long eklenecekGun = toplamYeniSaat / gezegenGunKacSaat;
    int sonSaat = (int)(toplamYeniSaat % gezegenGunKacSaat);

    struct tm t = {0};
    t.tm_year = this->yil - 1900;
    t.tm_mon = this->ay - 1;
    t.tm_mday = this->gun;
    
    t.tm_mday += (int)eklenecekGun;
    mktime(&t); 

    return new_Zaman(t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, sonSaat);
}
//İki zaman nesnesini karşılaştıran metod
int compareTo(Zaman this, Zaman other) {
    if (!this || !other) return 0; 
    if (this->yil != other->yil) return (this->yil < other->yil) ? -1 : 1;
    if (this->ay != other->ay) return (this->ay < other->ay) ? -1 : 1;
    if (this->gun != other->gun) return (this->gun < other->gun) ? -1 : 1;
    if (this->saat != other->saat) return (this->saat < other->saat) ? -1 : 1;
    return 0;
}
//Zaman nesnesini string formatında döndüren metod
char* toStringZaman(Zaman this) {
    if (!this) { // Güvenlik kontrolü
        char* na_str = strdup("N/A");
        if (!na_str) { perror("Zaman_toString_internal: strdup N/A failed"); exit(EXIT_FAILURE); }
        return na_str;
    }
    char* str = (char*)malloc(20 * sizeof(char));
    if (!str) { perror("Zaman_toString_internal: Malloc failed"); exit(EXIT_FAILURE); }
    sprintf(str, "%02d.%02d.%04d %02d:00", this->gun, this->ay, this->yil, this->saat);
    return str;
}
//Zaman nesnesinin tarih kısmını string formatında döndüren metod
char* toGunAyYilString(Zaman this) {
     if (!this) {
        char* na_str = strdup("N/A");
        if (!na_str) { perror("Zaman_toGunAyYilString_internal: strdup N/A failed"); exit(EXIT_FAILURE); }
        return na_str;
    }
    char* str = (char*)malloc(11 * sizeof(char));
    if (!str) { perror("Zaman_toGunAyYilString_internal: Malloc failed"); exit(EXIT_FAILURE); }
    sprintf(str, "%02d.%02d.%04d", this->gun, this->ay, this->yil);
    return str;
}
//Zaman nesnesinin bir kopyasını oluşturan metod
Zaman klon(Zaman this) { 
    if (!this) return NULL;
    return new_Zaman(this->yil, this->ay, this->gun, this->saat);
}
//Zaman sınıfı yıkıcı metodu
void delete_Zaman(Zaman this) { 
    if (!this) return;
    free(this);
}
//Zaman sınıfı kurucu metodu
Zaman new_Zaman(int yil, int ay, int gun, int saat) {
    Zaman this = (Zaman)malloc(sizeof(struct ZAMAN));
    if (!this) {
        perror("ZamanOlustur: Malloc failed");
        exit(EXIT_FAILURE);
    }
    this->yil = yil;
    this->ay = ay;
    this->gun = gun;
    this->saat = saat;

    this->saatIlerlet = &saatIlerlet;
    this->standartSaatIlerlet = &standartSaatIlerlet;
    this->ilerlet = &ilerlet;
    this->compareTo = &compareTo;
    this->toStringZaman = &toStringZaman;
    this->toGunAyYilString = &toGunAyYilString;
    this->klon = &klon;
    this->delete_Zaman = &delete_Zaman; 

    return this;
}
//Sadece tarih bilgisiyle yeni bir zaman nesnesi oluşturan metod
Zaman new_ZamanFromDate(int yil, int ay, int gun) {
    return new_Zaman(yil, ay, gun, 0);
}
//String formatındaki tarihten yeni bir zaman nesnesi oluşturan metod
Zaman new_ZamanFromString(char* tarihStr) {
    if (!tarihStr) return NULL;
    int d, m, y;
    if (sscanf(tarihStr, "%d.%d.%d", &d, &m, &y) == 3) {
        if (y > 0 && m >= 1 && m <= 12 && d >= 1 && d <= 31) {
            return new_Zaman(y, m, d, 0);
        }
    }
    fprintf(stderr, "new_ZamanFromString: Gecersiz tarih formati veya degeri: %s\n", tarihStr);
    return NULL;
}
