/*
 * @file: Ekran.h
 * @description: Ekran sınıfının tanımlandığı başlık dosyası.
 * @course: 1. Öğretim C Grubu
 * @assignment: 1. Ödev
 * @date: 17.11.2025
 * @author: Elif Sena Soysal - B231210059
 */
#ifndef EKRAN_H
#define EKRAN_H

#include "Shape.h"
#include "AnaListe.h"

// videoda istenen ekran boyutları
const int EKRAN_YUKSEKLIK = 25;
const int EKRAN_GENISLIK = 100;
const int CIZIM_YUKSEKLIGI = EKRAN_YUKSEKLIK - 1;
const int MIN_X_CIZIM = 12; // Şekil çizimi başl. koordinatı
const char MIN_Y_CIZIM = 21;

const char ARKA_PLAN_KARAKTERI = ' ';

class Ekran
{
private:
    char buffer[EKRAN_YUKSEKLIK][EKRAN_GENISLIK];
    void Sirala(Shape *sekiller[], int sekilSayisi);

public:
    Ekran();
    void Temizle();
    void Yazdir();
    void Ciz(Shape *sekiller[], int sekilSayisi);

    void SetPixel(int x, int y, char karakter);
    void MenuCiz(const char *menuMetni);
    void AnaListeCiz(AnaListe *anaListe);
};

#endif