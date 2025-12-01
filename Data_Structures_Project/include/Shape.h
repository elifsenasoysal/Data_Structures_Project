/*
* @file: Shape.h
* @description: Şekil sınıfının tanımlandığı başlık dosyası.
* @course: 1. Öğretim C Grubu
* @assignment: 1. Ödev
* @date: 17.11.2025
* @author: Elif Sena Soysal - B231210059
*/
#ifndef SHAPE_H
#define SHAPE_H
#include <string>
using namespace std;
class Ekran; 

class Shape {
public:
    int x, y; 
    int z;    
    char karakter;

    virtual string tipGetir() = 0; 

    Shape(int x, int y, int z, char kar);
    virtual ~Shape(); 

    virtual void draw(Ekran& ekran) = 0; 

    virtual int getGenislik();
    virtual int getYukseklik();
};

#endif