/*
 * @file: Star.cpp
 * @description: Yıldız sınıfının tanımlandığı dosya.
 * @course: 1. Öğretim C Grubu
 * @assignment: 1. Ödev
 * @date: 18.11.2025
 * @author: Elif Sena Soysal - B231210059
 */
#include "Star.h"
#include "Ekran.h"
#include <string>
Star::Star(int x, int y, int z, char kar, int h)
    : Shape(x, y, z, kar)
{
    if (h < 3)
    {
        this->yukseklik = 3;
    }
    else
    {
        this->yukseklik = h;
    }
}

int Star::getYukseklik()
{
    return yukseklik;
}

int Star::getGenislik()
{
    int max_idx = (yukseklik - 1) / 2;
    return 2 * max_idx + 1;
}

void Star::draw(Ekran &ekran)
{

    int max_idx = (yukseklik - 1) / 2;

    for (int i = 0; i < yukseklik; i++)
    {

        if (y + i >= CIZIM_YUKSEKLIGI)
            continue;

        int karakterSayisi;
        int baslangicX;

        if (i <= max_idx)
        {
            karakterSayisi = 2 * i + 1;
            baslangicX = x + max_idx - i;
        }
        else
        {
            int i_prime = yukseklik - 1 - i;
            karakterSayisi = 2 * i_prime + 1;
            baslangicX = x + (max_idx - i_prime);
        }

        for (int j = 0; j < karakterSayisi; j++)
        {
            ekran.SetPixel(baslangicX + j, y + i, karakter);
        }
    }
}

string Star::tipGetir() { return "STAR"; }