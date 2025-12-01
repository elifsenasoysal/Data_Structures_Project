/*
 * @file: SekilListesi.h
 * @description: Şekil listesi sınıfının metotlarının tanımlandığı dosya.
 * @course: 1. Öğretim C Grubu
 * @assignment: 1. Ödev
 * @date: 16.11.2025
 * @author: Elif Sena Soysal - B231210059
 */
#include "SekilListesi.h"
#include <iostream>

SekilListesi::SekilListesi()
{
    bas = nullptr;
    dugumSayisi = 0;
}

SekilListesi::~SekilListesi()
{
    SekilDugum *gecici = bas;
    while (gecici != nullptr)
    {
        SekilDugum *silinecekDugum = gecici;
        gecici = gecici->sonraki;

        delete silinecekDugum->veri;
        delete silinecekDugum;
    }
}

void SekilListesi::ekle(Shape *yeniSekil)
{
    SekilDugum *yeniDugum = new SekilDugum(yeniSekil);

    if (bas == nullptr)
    {
        bas = yeniDugum;
    }
    else
    {
        SekilDugum *gecici = bas;
        while (gecici->sonraki != nullptr)
        {
            gecici = gecici->sonraki;
        }
        gecici->sonraki = yeniDugum;
    }
    dugumSayisi++;
}

int SekilListesi::say()
{
    return dugumSayisi;
}

Shape *SekilListesi::get(int indeks)
{
    if (indeks < 0 || indeks >= dugumSayisi)
    {
        return nullptr;
    }

    SekilDugum *gecici = bas;
    for (int i = 0; i < indeks; i++)
    {
        gecici = gecici->sonraki;
    }

    return gecici->veri;
}

//Ekran::Ciz metoduna veri göndermek için
void SekilListesi::diziyeAktar(Shape *dizi[])
{
    SekilDugum *gecici = bas;
    int indeks = 0;
    while (gecici != nullptr)
    {
        dizi[indeks] = gecici->veri;
        gecici = gecici->sonraki;
        indeks++;
    }
}

void SekilListesi::sil(int indeks)
{
    if (bas == nullptr || indeks < 0 || indeks >= dugumSayisi)
    {
        return;
    }

    SekilDugum *silinecekDugum = nullptr;

    if (indeks == 0)
    {
        silinecekDugum = bas;
        bas = bas->sonraki;
    }
    else
    {
        SekilDugum *onceki = bas;
        for (int i = 0; i < indeks - 1; i++)
        {
            if (onceki->sonraki == nullptr)
                return;
            onceki = onceki->sonraki;
        }

        silinecekDugum = onceki->sonraki;

        if (silinecekDugum == nullptr)
            return;

        onceki->sonraki = silinecekDugum->sonraki;
    }

    if (silinecekDugum != nullptr)
    {
        if (silinecekDugum->veri != nullptr)
        {
            delete silinecekDugum->veri;
        }
        delete silinecekDugum;
        dugumSayisi--;
    }
}