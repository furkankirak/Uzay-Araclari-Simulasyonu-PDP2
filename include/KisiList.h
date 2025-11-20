
#ifndef KISILIST_H
#define KISILIST_H

#include "Kisi.h" 
#include "boolean.h"
 

struct KISI_LISTESI {
    Kisi* kisiler; 
    int sayi;
    int kapasite;

    void (*ekleKisiList)(struct KISI_LISTESI*, Kisi);
    Kisi (*getirKisiList)( struct KISI_LISTESI*, int);
    int (*adetKisiList)( struct KISI_LISTESI*);
    void (*delete_KisiList)(struct KISI_LISTESI*, Boolean);
};

typedef struct KISI_LISTESI* KisiList;

KisiList new_KisiList(int);

void ekleKisiList(KisiList, Kisi);
Kisi getirKisiList( KisiList, int);
int adetKisiList( KisiList);
void delete_KisiList(KisiList, Boolean);


#endif