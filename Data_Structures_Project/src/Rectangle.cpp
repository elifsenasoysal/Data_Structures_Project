/*
* @file: Rectangle.cpp
* @description: Dikdörtgen şeklinin metotlarının tanımlandığı dosya.
* @course: 1. Öğretim C Grubu
* @assignment: 1. Ödev
* @date: 17.11.2025
* @author: Elif Sena Soysal - B231210059
*/
#include "Rectangle.h"
#include "Ekran.h" 
#include <string>

Rectangle::Rectangle(int x, int y, int z, char kar, int w, int h)
    : Shape(x, y, z, kar), genislik(w), yukseklik(h) {
}

void Rectangle::draw(Ekran& ekran) {
    for (int i = y; i < y + yukseklik; i++) {
        for (int j = x; j < x + genislik; j++) {
            ekran.SetPixel(j, i, karakter);
        }
    }
}

int Rectangle::getGenislik() {
    return genislik;
}

int Rectangle::getYukseklik() {
    return yukseklik;
}

string Rectangle::tipGetir() { return "RECT"; }