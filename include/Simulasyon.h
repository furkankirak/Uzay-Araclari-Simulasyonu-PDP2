#ifndef SIMULASYON_H
#define SIMULASYON_H

#include "GezegenListesi.h"
#include "UzayAraciList.h"
#include "KisiList.h"
#include "Zaman.h"
#include "boolean.h"


struct SIMULASYON {
    GezegenList gezegenler;
    UzayAraciList uzayAraclari;
    KisiList tumKisiler;
    Zaman evrenselZaman;
    Boolean simulasyonDevamEdiyor;
    int adimSayisi;

    void (*delete_Simulasyon)(struct SIMULASYON* );
    Boolean (*adimAt)(struct SIMULASYON* );
    void (*calistir)(struct SIMULASYON*);
    Boolean (*veriYukle)(struct SIMULASYON* );


};

typedef struct SIMULASYON* Simulasyon;

Simulasyon new_Simulasyon();
void delete_Simulasyon(Simulasyon );

Boolean adimAt(Simulasyon );
void calistir(Simulasyon );
Boolean veriYukle(Simulasyon );

#endif