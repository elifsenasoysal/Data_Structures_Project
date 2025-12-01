/*
* @file: AnaListe.h
* @description: AnaListe sınıfının tanımlandığı başlık dosyası.
* @course: 1. Öğretim C Grubu
* @assignment: 1. Ödev
* @date: 20.11.2025
* @author: Elif Sena Soysal - B231210059
*/
#ifndef ANALISTE_H
#define ANALISTE_H

#include "AnaDugum.h"
#include "SekilListesi.h"

class AnaListe
{
private:
    AnaDugum *bas;
    AnaDugum *son;
    int dugumSayisi;

    const int GORUNUR_DUGUM_SAYISI = 6;

    AnaDugum *atlaGeri(AnaDugum *basla, int adim);

public:
    AnaDugum *aktifDugum;
    AnaDugum *gorunurBas;

    AnaListe();
    ~AnaListe();

    void ekle(SekilListesi *liste);
    void gezinIleri();
    void gezinGeri();
    void silAktifDugum();

    SekilListesi *getAktifListe();

    AnaDugum *getGorunurBas() { return gorunurBas; }

    AnaDugum *getBas()
    {
        return bas;
    }

    int say();
};

#endif