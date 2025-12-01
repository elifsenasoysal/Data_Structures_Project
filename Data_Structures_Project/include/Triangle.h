/*
 * @file: Triangle.h
 * @description: Üçgen sınıfının tanımlandığı başlık dosyası.
 * @course: 1. Öğretim C Grubu
 * @assignment: 1. Ödev
 * @date: 18.11.2025
 * @author: Elif Sena Soysal - B231210059
 */

#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "Shape.h"

class Triangle : public Shape
{
private:
    int yukseklik;

public:
    // kurucu
    Triangle(int x, int y, int z, char kar, int h);

    virtual void draw(Ekran &ekran) override;

    virtual int getGenislik() override;
    virtual int getYukseklik() override;

    virtual std::string tipGetir() override;
};

#endif