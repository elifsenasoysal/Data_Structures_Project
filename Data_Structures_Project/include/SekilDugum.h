/*
* @file: SekilDugum.h
* @description: Şekil düğümü sınıfının tanımlandığı başlık dosyası.
* @course: 1. Öğretim C Grubu
* @assignment: 1. Ödev
* @date: 116.11.2025
* @author: Elif Sena Soysal - B231210059
*/
#ifndef SEKILDUGUM_H
#define SEKILDUGUM_H

#include "Shape.h"

class SekilDugum {
public:
    Shape* veri;
    SekilDugum* sonraki;  

    // Yapıcı metot
    SekilDugum(Shape* veri);
};

#endif