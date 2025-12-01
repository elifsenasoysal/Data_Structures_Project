/*
* @file: Dosya.h
* @description: Dosya yönetimi sınıfının tanımlandığı başlık dosyası.
* @course: 1. Öğretim C Grubu
* @assignment: 1. Ödev
* @date: 20.11.2025
* @author: Elif Sena Soysal - B231210059
*/
#ifndef DOSYA_H
#define DOSYA_H

#include "AnaListe.h"
#include <string>

class DosyaYonetimi {
private:
    const std::string dosyaAdi = "veriler.txt"; 

public:
    void DosyayaYaz(AnaListe* anaListe);

    void DosyadanOku(AnaListe* anaListe);
};

#endif