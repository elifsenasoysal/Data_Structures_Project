/*
* @file: Ekran.cpp
* @description: Ekran sınıfının metotlarının tanımlandığı dosya.
* @course: 1. Öğretim C Grubu
* @assignment: 1. Ödev
* @date: 17.11.2025
* @author: Elif Sena Soysal - B231210059
*/
#include "Ekran.h"
#include <iostream>
#include <string.h> // strlen için

Ekran::Ekran()
{
    Temizle();
}

void Ekran::Temizle()
{
    // Tüm buffer'ı (menü satırı dahil) temizle
    for (int i = 0; i < EKRAN_YUKSEKLIK; i++)
    {
        for (int j = 0; j < EKRAN_GENISLIK; j++)
        {
            buffer[i][j] = ARKA_PLAN_KARAKTERI;
        }
    }
    // Menü satırını (son satır) temizle (boşluk ile)
    for (int j = 0; j < EKRAN_GENISLIK; j++)
    {
        buffer[EKRAN_YUKSEKLIK - 1][j] = ' ';
    }
}

void Ekran::Yazdir()
{
    for (int i = 0; i < EKRAN_YUKSEKLIK; i++)
    {
        for (int j = 0; j < EKRAN_GENISLIK; j++)
        {
            std::cout << buffer[i][j];
        }
        if (i < EKRAN_YUKSEKLIK - 1) // Son satırdan sonra endl atlama
            std::cout << std::endl;
    }
}

// GÜNCELLENDİ: SetPixel artık CIZIM_YUKSEKLIGI'ni (24) baz alıyor
void Ekran::SetPixel(int x, int y, char karakter)
{
    // Sınır kontrolü (Artık son satıra [menüye] çizim yapamaz)
    if (y >= 0 && y < CIZIM_YUKSEKLIGI && x >= 0 && x < EKRAN_GENISLIK)
    {
        buffer[y][x] = karakter;
    }
}

void Ekran::Sirala(Shape *sekiller[], int sekilSayisi)
{
    // (Sıralama kodu aynı, buraya eklenmedi)
    // ...
    for (int i = 0; i < sekilSayisi - 1; i++)
    {
        int min_idx = i;
        for (int j = i + 1; j < sekilSayisi; j++)
        {
            if (sekiller[j]->z < sekiller[min_idx]->z)
                min_idx = j;
        }
        Shape *temp = sekiller[min_idx];
        sekiller[min_idx] = sekiller[i];
        sekiller[i] = temp;
    }
}

void Ekran::Ciz(Shape *sekiller[], int sekilSayisi)
{
    Sirala(sekiller, sekilSayisi);
    for (int i = 0; i < sekilSayisi; i++)
    {
        sekiller[i]->draw(*this);
    }
}
// src/Ekran.cpp: Ekran::MenuCiz metodu

// Sabit: Ana Listenin kapladığı sütun sayısı (Örn: * 5 * <-  toplam 7, boşlukla 8)
// src/Ekran.cpp: Ekran::MenuCiz metodu

void Ekran::MenuCiz(const char* menuMetni) {
    // BURASI Y=0 İDİ. Tekrar en alt satıra (indeks 24) dönüyoruz.
    int menuYeri = EKRAN_YUKSEKLIK - 1; 
    int metinUzunlugu = strlen(menuMetni);
    
    // YENİ DÜZELTME: Menüyü x=0'dan başlatıp tüm genişliğe yayıyoruz.
    for (int i = 0; i < EKRAN_GENISLIK; i++) {
        if (i < metinUzunlugu) {
            buffer[menuYeri][i] = menuMetni[i];
        } else {
            buffer[menuYeri][i] = ' '; 
        }
    }
}

// src/Ekran.cpp dosyasının bir yerine ekleyin:

// src/Ekran.cpp: Ekran::AnaListeCiz metodu

// src/Ekran.cpp: Ekran::AnaListeCiz metodu

void Ekran::AnaListeCiz(AnaListe* anaListe) {
    if (anaListe == nullptr || anaListe->getGorunurBas() == nullptr) return;

    AnaDugum* mevcutDugum = anaListe->getGorunurBas(); 
    
    // y=1'den başlıyoruz (y=0 menüye ait)
    int y_pos = 1; 
    const int DUGUM_SATIR_SAYISI = 4; // 3 çizim + 1 boşluk
    
    // Total physical rows: 25. Son indeks: 24.
    
    while (mevcutDugum != nullptr)
    {
        // YALNIZCA GEREKLİ OLAN KOŞUL: Çizilecek son satır (y_pos + 3) ekranı aşarsa dur.
        if (y_pos + (DUGUM_SATIR_SAYISI - 1) >= EKRAN_YUKSEKLIK) break;

        int sayi = mevcutDugum->veri->say();

        // 1. Kutu Çizimi (3 Satır)
        // Genişlik 7 karakter (*******)

        // Satır 1: Üst Sınır (y_pos)
        for (int i = 0; i < 7; i++)
            SetPixel(i, y_pos, '*');

        // Satır 2: Sayı ve Yan Çizgiler (y_pos + 1)
        SetPixel(0, y_pos + 1, '*');
        SetPixel(6, y_pos + 1, '*');

        // Sayı Çizimi (Ortada, x=3'ün etrafında)
        if (sayi >= 100)
        {
            SetPixel(2, y_pos + 1, (sayi / 100) + '0');
            SetPixel(3, y_pos + 1, ((sayi % 100) / 10) + '0');
            SetPixel(4, y_pos + 1, (sayi % 10) + '0');
        }
        else if (sayi >= 10)
        {
            SetPixel(2, y_pos + 1, (sayi / 10) + '0');
            SetPixel(3, y_pos + 1, (sayi % 10) + '0');
        }
        else
        {
            SetPixel(3, y_pos + 1, sayi + '0');
        }

        // Satır 3: Alt Sınır (y_pos + 2)
        for (int i = 0; i < 7; i++)
            SetPixel(i, y_pos + 2, '*');

        // 2. Aktiflik İşaretleyicisi (<-)
        if (mevcutDugum == anaListe->aktifDugum)
        {
            // İşaretleyici Kutuya Yapışık (x=8)
            SetPixel(7, y_pos, ' '); // Satır 1 boşluk
            SetPixel(8, y_pos, '<');
            SetPixel(9, y_pos, '-');

            SetPixel(7, y_pos + 1, ' '); // Satır 2 boşluk
            SetPixel(8, y_pos + 1, '<');
            SetPixel(9, y_pos + 1, '-');

            SetPixel(7, y_pos + 2, ' '); // Satır 3 boşluk
            SetPixel(8, y_pos + 2, '<');
            SetPixel(9, y_pos + 2, '-');
        }

        mevcutDugum = mevcutDugum->sonraki;

        y_pos += DUGUM_SATIR_SAYISI;
    }
}