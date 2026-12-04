/**
 * @file Karakter.cpp
 * @description Satır temsil değerini boşluğa veya büyük harfe dönüştürür.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 04.12.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#include "Karakter.h"

#include <stdexcept>

Karakter::Karakter(int temsilDegeri)
    : isaret(' ')
{
    if (temsilDegeri < 0) {
        throw std::invalid_argument("Satir temsil degeri negatif olamaz.");
    }
    if (temsilDegeri != 32) {
        isaret = static_cast<char>('A' + temsilDegeri % 26);
    }
}

char Karakter::deger() const
{
    return isaret;
}

bool Karakter::boslukMu() const
{
    return isaret == ' ';
}
