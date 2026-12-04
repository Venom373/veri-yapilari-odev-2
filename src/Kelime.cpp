/**
 * @file Kelime.cpp
 * @description Harf düğümlerini ekler, sırayla yazdırır ve temizler.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 04.12.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#include "Kelime.h"

#include <ostream>
#include <stdexcept>

Kelime::Kelime()
    : ilk(nullptr), son(nullptr)
{
}

Kelime::~Kelime()
{
    while (ilk != nullptr) {
        HarfDugumu* sonraki = ilk->sonraki;
        delete ilk;
        ilk = sonraki;
    }
}

void Kelime::ekle(Karakter karakter)
{
    if (karakter.boslukMu()) {
        throw std::invalid_argument("Kelimeye bosluk eklenemez.");
    }

    HarfDugumu* yeni = new HarfDugumu{karakter, nullptr};
    if (son == nullptr) {
        ilk = yeni;
    } else {
        son->sonraki = yeni;
    }
    son = yeni;
}

void Kelime::yaz(std::ostream& cikti) const
{
    for (const HarfDugumu* dugum = ilk; dugum != nullptr; dugum = dugum->sonraki) {
        cikti.put(dugum->karakter.deger());
    }
}
