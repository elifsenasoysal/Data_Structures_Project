/*
 * @file: AnaListe.cpp
 * @description: AnaListe sınıfının metotlarının tanımlandığı dosya.
 * @course: 1. Öğretim C Grubu
 * @assignment: 1. Ödev
 * @date: 20.11.2025
 * @author: Elif Sena Soysal - B231210059
 */
#include "AnaListe.h"
#include <iostream>

// AnaListe kurucu
AnaListe::AnaListe() : bas(nullptr), son(nullptr), aktifDugum(nullptr), dugumSayisi(0), gorunurBas(nullptr)
{
}

AnaListe::~AnaListe()
{
    AnaDugum *gecici = bas;
    while (gecici != nullptr)
    {
        AnaDugum *silinecekDugum = gecici;
        gecici = gecici->sonraki;

        delete silinecekDugum->veri;
        delete silinecekDugum;
    }
}

void AnaListe::ekle(SekilListesi *liste)
{
    AnaDugum *yeniDugum = new AnaDugum(liste);

    if (bas == nullptr)
    {
        bas = yeniDugum;
        son = yeniDugum;
        aktifDugum = yeniDugum;
    }
    else
    {
        son->sonraki = yeniDugum;
        yeniDugum->onceki = son;
        son = yeniDugum;
    }
    dugumSayisi++;

    if (dugumSayisi == 1)
    {
        gorunurBas = bas;
    }
}

void AnaListe::gezinIleri()
{
    if (aktifDugum == nullptr || aktifDugum->sonraki == nullptr)
        return;
    aktifDugum = aktifDugum->sonraki;
    AnaDugum *temp = gorunurBas;
    int index_fark = 0;
    while (temp != nullptr && temp != aktifDugum)
    {
        temp = temp->sonraki;
        index_fark++;
    }

    if (index_fark >= GORUNUR_DUGUM_SAYISI)
    {
        gorunurBas = aktifDugum;
    }
}

void AnaListe::gezinGeri()
{
    if (aktifDugum == nullptr || aktifDugum->onceki == nullptr)
        return;

    aktifDugum = aktifDugum->onceki;
    if (aktifDugum == gorunurBas->onceki)
    {
        AnaDugum *yeni_bas = aktifDugum;
        for (int i = 0; i < GORUNUR_DUGUM_SAYISI - 1; i++)
        {
            if (yeni_bas)
                yeni_bas = yeni_bas->onceki;
        }

        if (yeni_bas != nullptr)
        {
            gorunurBas = yeni_bas;
        }
        else
        {
            gorunurBas = bas;
        }
    }
}

AnaDugum *AnaListe::atlaGeri(AnaDugum *basla, int adim)
{
    AnaDugum *temp = basla;
    for (int i = 0; i < adim && temp != nullptr; i++)
    {
        temp = temp->onceki;
    }
    return temp;
}

SekilListesi *AnaListe::getAktifListe()
{
    if (aktifDugum != nullptr)
    {
        return aktifDugum->veri;
    }
    return nullptr;
}

int AnaListe::say()
{
    return dugumSayisi;
}

void AnaListe::silAktifDugum()
{
    if (aktifDugum == nullptr)
        return;

    AnaDugum *silinecek = aktifDugum;

    if (silinecek->sonraki != nullptr)
    {
        aktifDugum = silinecek->sonraki;
    }
    else if (silinecek->onceki != nullptr)
    {
        aktifDugum = silinecek->onceki;
    }
    else
    {
        aktifDugum = nullptr;
    }

    if (silinecek == gorunurBas)
    {
        gorunurBas = aktifDugum;
    }

    if (silinecek->onceki != nullptr)
    {
        silinecek->onceki->sonraki = silinecek->sonraki;
    }
    else
    {
        bas = silinecek->sonraki;
    }

    if (silinecek->sonraki != nullptr)
    {
        silinecek->sonraki->onceki = silinecek->onceki;
    }
    else
    {
        son = silinecek->onceki;
    }

    if (silinecek->veri != nullptr)
    {
        delete silinecek->veri;
    }
    delete silinecek;

    dugumSayisi--;

    if (dugumSayisi == 0)
    {
        bas = nullptr;
        son = nullptr;
        gorunurBas = nullptr;
    }
}