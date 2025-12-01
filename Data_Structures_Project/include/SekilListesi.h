/*
* @file: SekilListesi.h
* @description: Şekil listesi sınıfının tanımlandığı başlık dosyası.
* @course: 1. Öğretim C Grubu
* @assignment: 1. Ödev
* @date: 16.11.2025
* @author: Elif Sena Soysal - B231210059
*/
#ifndef SEKILLISTESI_H
#define SEKILLISTESI_H

#include "SekilDugum.h"

class SekilListesi {
private:
    SekilDugum* bas; 
    int dugumSayisi; 

public:
    SekilListesi();
    ~SekilListesi(); 

    void ekle(Shape* yeniSekil); 
    Shape* get(int indeks); 
    int say(); 
    void diziyeAktar(Shape* dizi[]);

    void sil(int indeks);
};

#endif