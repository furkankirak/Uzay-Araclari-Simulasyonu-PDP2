#ifndef VERIBASLATICI_H
#define VERIBASLATICI_H

#include "DosyaOkuma.h"

struct VERIBASLATICI {
    void (*baslatVerileri)(struct VERIBASLATICI* , GezegenList , UzayAraciList , KisiList );
    Zaman (*bulEnErkenEvrenselBaslangic)(struct VERIBASLATICI* , GezegenList );
    
    void (*delete_VeriBaslatici)(struct VERIBASLATICI* );
};
typedef struct VERIBASLATICI* VeriBaslatici;

VeriBaslatici new_VeriBaslatici();
void delete_VeriBaslatici(VeriBaslatici);

#endif