// GazDeviGezegen.h
#ifndef GAZDEVIGEZEGEN_H
#define GAZDEVIGEZEGEN_H

#include "Gezegen.h"

struct GAZ_DEVI_GEZEGEN {
    Gezegen super;
};
typedef struct GAZ_DEVI_GEZEGEN* GazDeviGezegen;

GazDeviGezegen new_GazDeviGezegen( char*, int, Zaman);

void yaslanmacarpaniayarla(GazDeviGezegen);

void delete_GazDeviGezegen(GazDeviGezegen);

#endif // GAZDEVIGEZEGEN_H