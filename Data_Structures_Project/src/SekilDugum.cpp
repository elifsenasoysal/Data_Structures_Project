/*
* @file: SekilDugum.h
* @description: Şekil düğümü sınıfının metotlarının tanımlandığı dosya.
* @course: 1. Öğretim C Grubu
* @assignment: 1. Ödev
* @date: 16.11.2025
* @author: Elif Sena Soysal - B231210059
*/
#include "SekilDugum.h"

SekilDugum::SekilDugum(Shape* veri) {
    this->veri = veri;
    this->sonraki = nullptr;
}