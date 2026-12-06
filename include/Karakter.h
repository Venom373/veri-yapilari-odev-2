/**
 * @file Karakter.h
 * @description Bir satırın temsil değerinden üretilen karakteri saklar.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 27.11.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#ifndef KARAKTER_H
#define KARAKTER_H

class Karakter
{
public:
    explicit Karakter(int temsilDegeri);

    char deger() const;
    bool boslukMu() const;

private:
    char isaret;
};

#endif
