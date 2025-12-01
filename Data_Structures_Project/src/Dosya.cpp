/*
* @file: Dosya.cpp
* @description: Dosya yönetimi sınıfının metotlarının tanımlandığı dosya.
* @course: 1. Öğretim C Grubu
* @assignment: 1. Ödev
* @date: 20.11.2025
* @author: Elif Sena Soysal - B231210059
*/
#include "Dosya.h"
#include "Rectangle.h"
#include "Triangle.h"
#include "Star.h"
#include <fstream>
#include <iostream>

void DosyaYonetimi::DosyayaYaz(AnaListe* anaListe) {
    std::ofstream dosya(dosyaAdi);
    
    if (!dosya.is_open()) return;

    // ana listedeki düğüm sayısını yaz
    dosya << anaListe->say() << "\n";

    AnaDugum* tempAna = anaListe->getBas();
    while (tempAna != nullptr) {
        SekilListesi* sekilListesi = tempAna->veri;
        
        //düğümdeki şekil sayısını yaz
        dosya << sekilListesi->say() << "\n";

        for(int i = 0; i < sekilListesi->say(); i++) {
            Shape* s = sekilListesi->get(i);
            if(s != nullptr) {
                // FORMAT: TIP X Y Z KARAKTER GENISLIK YUKSEKLIK
                dosya << s->tipGetir() << " " 
                      << s->x << " " 
                      << s->y << " " 
                      << s->z << " " 
                      << (int)s->karakter << " " // char'ı int olarak saklamak daha güvenliy
                      << s->getGenislik() << " " 
                      << s->getYukseklik() << "\n";
            }
        }
        tempAna = tempAna->sonraki;
    }
    dosya.close();
    std::cout << "Veriler " << dosyaAdi << " dosyasina kaydedildi.\n";
}

void DosyaYonetimi::DosyadanOku(AnaListe* anaListe) {
    std::ifstream dosya(dosyaAdi);
    
    if (!dosya.is_open()) {
        std::cout << "Kayit dosyasi bulunamadi! Rasgele olusturuluyor...\n";
        return; // dosya yoksa main'de rastgele oluştur
    }

    int anaDugumSayisi;
    dosya >> anaDugumSayisi;

    for(int i = 0; i < anaDugumSayisi; i++) {
        int sekilSayisi;
        dosya >> sekilSayisi;

        SekilListesi* yeniListe = new SekilListesi();

        for(int j = 0; j < sekilSayisi; j++) {
            std::string tip;
            int x, y, z, karInt, w, h;
            
            dosya >> tip >> x >> y >> z >> karInt >> w >> h;
            char kar = (char)karInt;

            if (tip == "RECT") {
                yeniListe->ekle(new Rectangle(x, y, z, kar, w, h));
            } else if (tip == "TRI") {
                yeniListe->ekle(new Triangle(x, y, z, kar, h));
            } else if (tip == "STAR") {
                yeniListe->ekle(new Star(x, y, z, kar, h));
            }
        }
        anaListe->ekle(yeniListe);
    }
    dosya.close();
    std::cout << "Veriler dosyadan yüklendi.\n";
}