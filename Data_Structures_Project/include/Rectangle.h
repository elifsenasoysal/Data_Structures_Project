/*
* @file: Rectangle.h
* @description: Dikdörtgen sınıfının tanımlandığı başlık dosyası.
* @course: 1. Öğretim C Grubu
* @assignment: 1. Ödev
* @date: 17.11.2025
* @author: Elif Sena Soysal - B231210059
*/
#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "Shape.h" 


class Rectangle : public Shape {
public:
    int genislik, yukseklik;

    Rectangle(int x, int y, int z, char kar, int w, int h);
    
    virtual void draw(Ekran& ekran) override;

    virtual int getGenislik() override;
    virtual int getYukseklik() override;

    virtual std::string tipGetir() override;
};

#endif