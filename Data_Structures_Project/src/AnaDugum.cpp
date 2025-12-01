/*
* @file: AnaDugum.cpp
* @description: AnaDugum sınıfının metotlarının tanımlandığı dosya.
* @course: 1. Öğretim C Grubu
* @assignment: 1. Ödev
* @date: 20.11.2025
* @author: Elif Sena Soysal - B231210059
*/
#include "AnaDugum.h"

AnaDugum::AnaDugum(SekilListesi* liste) {
    this->veri = liste;
    this->sonraki = nullptr;
    this->onceki = nullptr;
}