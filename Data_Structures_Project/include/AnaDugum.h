/*
 * @file: AnaDugum.h
 * @description: AnaDugum sınıfının tanımlandığı başlık dosyası.
 * @course: 1. Öğretim C Grubu
 * @assignment: 1. Ödev
 * @date: 20.11.2025
 * @author: Elif Sena Soysal - B231210059
 */
#ifndef ANADUGUM_H
#define ANADUGUM_H

#include "SekilListesi.h"

class AnaDugum
{
public:
    SekilListesi *veri; // tek yönlü listeyi tutmak için
    AnaDugum *sonraki;
    AnaDugum *onceki;

    // yapıcı metot
    AnaDugum(SekilListesi *liste);
};

#endif