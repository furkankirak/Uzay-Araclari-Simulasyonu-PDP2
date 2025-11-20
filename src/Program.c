/**
* @file Program.c
* @description  Main fonksiyonu,Programın ana giriş noktası, simulasyon nesnesini oluşturur, çalıştırır.
* @course 2-A
* @assignment Odev-2
* @date 10.05.2025
* @author Furkan KIRAK - furkan.kirak@ogr.sakarya.edu.tr
*/

#include "Simulasyon.h"
#include <stdio.h>

int main() {
    // Simülasyon nesnesini oluştur
    Simulasyon benimSimulasyon = new_Simulasyon();
    if (!benimSimulasyon) {
        fprintf(stderr, "Ana program: Simulasyon nesnesi olusturulamadi!\n"); fflush(stderr);
        return 1;
    }
    // Simülasyonu çalıştır (Start butonu)
    if (benimSimulasyon->calistir) {
        benimSimulasyon->calistir(benimSimulasyon);
    } else { 
        fprintf(stderr, "Ana program: calistir fonksiyon isaretcisi NULL!\n"); fflush(stderr);
    }

    // Simülasyon bittikten sonra kaynakları temizler
    if (benimSimulasyon->delete_Simulasyon) {
        benimSimulasyon->delete_Simulasyon(benimSimulasyon);
    } else {
        fprintf(stderr, "Ana program: delete_Simulasyon fonksiyon isaretcisi NULL!\n"); fflush(stderr);
    }
    benimSimulasyon = NULL;

    return 0;
}