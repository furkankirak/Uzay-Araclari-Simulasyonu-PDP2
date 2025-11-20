#ifndef KONSOLARAYUZU_H
#define KONSOLARAYUZU_H

#include "GezegenListesi.h"
#include "UzayAraciList.h"
#include "Zaman.h"  


struct KONSOLARAYUZU {

    void (*ekraniTemizle)(struct KONSOLARAYUZU*);
    void (*simulasyonDurumunuYazdir)(struct KONSOLARAYUZU*, GezegenList, UzayAraciList, Zaman, int);
    
    void (*delete_KonsolArayuzu)(struct KONSOLARAYUZU*);
};
typedef struct KONSOLARAYUZU* KonsolArayuzu;
KonsolArayuzu new_KonsolArayuzu();
void delete_KonsolArayuzu(KonsolArayuzu);

#endif