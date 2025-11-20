#ifndef KAYACGEZEGEN_H
#define KAYACGEZEGEN_H

#include "Gezegen.h"

struct KAYAC_GEZEGEN {
    Gezegen super; 

};
typedef struct KAYAC_GEZEGEN* KayacGezegen;

KayacGezegen new_KayacGezegen( char*, int, Zaman);

void yaslanmaCarpaniAyarla(KayacGezegen);

void delete_KayacGezegen(KayacGezegen); 

#endif