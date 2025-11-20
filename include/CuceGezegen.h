#ifndef CUCEGEZEGEN_H
#define CUCEGEZEGEN_H

#include "Gezegen.h"

struct CUCE_GEZEGEN {
    Gezegen super;
};
typedef struct CUCE_GEZEGEN* CuceGezegen;

CuceGezegen new_CuceGezegen( char*, int, Zaman);

void yaslanmacarpaniAyarla(CuceGezegen);

void delete_CuceGezegen(CuceGezegen);

#endif