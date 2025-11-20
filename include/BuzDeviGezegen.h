#ifndef BUZDEVIGEZEGEN_H
#define BUZDEVIGEZEGEN_H

#include "Gezegen.h"

struct BUZ_DEVI_GEZEGEN {
    Gezegen super;
};
typedef struct BUZ_DEVI_GEZEGEN* BuzDeviGezegen;

BuzDeviGezegen new_BuzDeviGezegen( char*, int, Zaman);

void yaslanmaCarpaniayarla(BuzDeviGezegen);

void delete_BuzDeviGezegen(BuzDeviGezegen);

#endif