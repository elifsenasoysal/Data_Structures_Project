/*
 * @file: Shape.cpp
 * @description: Şekil sınıfının tanımlandığı dosya.
 * @course: 1. Öğretim C Grubu
 * @assignment: 1. Ödev
 * @date: 17.11.2025
 * @author: Elif Sena Soysal - B231210059
 */
#include "Shape.h"
#include "Ekran.h"

Shape::Shape(int x, int y, int z, char kar)
    : x(x), y(y), z(z), karakter(kar)
{
}

Shape::~Shape()
{
}

int Shape::getGenislik()
{
    return 1;
}

int Shape::getYukseklik()
{
    return 1;
}