/*
 * @file: Triangle.cpp
 * @description: Üçgen sınıfının tanımlandığı dosya.
 * @course: 1. Öğretim C Grubu
 * @assignment: 1. Ödev
 * @date: 18.11.2025
 * @author: Elif Sena Soysal - B231210059
 */
#include "Triangle.h"
#include "Ekran.h"
#include <string>
Triangle::Triangle(int x, int y, int z, char kar, int h)
    : Shape(x, y, z, kar), yukseklik(h)
{
}

int Triangle::getYukseklik()
{
    return yukseklik;
}

int Triangle::getGenislik()
{
    return 2 * (yukseklik - 1) + 1;
}

void Triangle::draw(Ekran &ekran)
{
    for (int i = 0; i < yukseklik; i++)
    {

        if (y + i >= CIZIM_YUKSEKLIGI)
            continue;

        int karakterSayisi = 2 * i + 1;
        int baslangicX = x + (yukseklik - 1) - i;

        for (int j = 0; j < karakterSayisi; j++)
        {
            ekran.SetPixel(baslangicX + j, y + i, karakter);
        }
    }
}

string Triangle::tipGetir() { return "TRI"; }