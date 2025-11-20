#ifndef GEZEGENLISTESI_H
#define GEZEGENLISTESI_H

#include "Gezegen.h"
#include "Boolean.h"


struct GEZEGEN_LISTESI {
    Gezegen* gezegenler_dizisi; 
    int sayi;
    int kapasite;

    void (*ekleGezegenList)(struct GEZEGEN_LISTESI*, Gezegen);
    Gezegen (*getirGezegenList)( struct GEZEGEN_LISTESI*, int);
    int (*adetGezegenList)( struct GEZEGEN_LISTESI*);
    void (*delete_GezegenList)(struct GEZEGEN_LISTESI*, Boolean);
};

typedef struct GEZEGEN_LISTESI* GezegenList;

GezegenList new_GezegenList(int);
void delete_GezegenList(GezegenList, Boolean);

void ekleGezegenList(GezegenList, Gezegen);
Gezegen getirGezegenList( GezegenList, int);
int adetGezegenList( GezegenList);


#endif