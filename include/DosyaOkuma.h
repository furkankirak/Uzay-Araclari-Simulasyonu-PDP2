#ifndef DOSYAOKUMA_H
#define DOSYAOKUMA_H

#include "GezegenListesi.h"
#include "UzayAraciList.h"
#include "KisiList.h"

struct DOSYAOKUMA {

    char* (*oku_tumIcerik)(struct DOSYAOKUMA* , const char* );
    GezegenList (*oku_gezegenler)(struct DOSYAOKUMA* , const char* );
    UzayAraciList (*oku_araclar)(struct DOSYAOKUMA* , const char* , GezegenList );
    KisiList (*oku_kisiler)(struct DOSYAOKUMA* , const char* , UzayAraciList );
    void (*delete_DosyaOkuma)(struct DOSYAOKUMA* ); // "Yok edici"
};

typedef struct DOSYAOKUMA* DosyaOkuma;

DosyaOkuma new_DosyaOkuma();

#endif