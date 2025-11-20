#ifndef UZAYARACILIST_H
#define UZAYARACILIST_H

#include "UzayAraci.h"
#include "boolean.h"

struct UZAY_ARACI_LISTESI {
    UzayAraci* araclar; 
    int sayi;
    int kapasite;

    void (*ekleUzayAraciList)(struct UZAY_ARACI_LISTESI*, UzayAraci);
    UzayAraci (*getirUzayAraciList)( struct UZAY_ARACI_LISTESI*, int);
    int (*adetUzayAraciList)( struct UZAY_ARACI_LISTESI*);
    void (*delete_UzayAraciList)(struct UZAY_ARACI_LISTESI*, Boolean);
};

typedef struct UZAY_ARACI_LISTESI* UzayAraciList;

UzayAraciList new_UzayAraciList(int);

void ekleUzayAraciList(UzayAraciList, UzayAraci);
UzayAraci getirUzayAraciList( UzayAraciList, int);
int adetUzayAraciList( UzayAraciList);
void delete_UzayAraciList(UzayAraciList, Boolean);

#endif