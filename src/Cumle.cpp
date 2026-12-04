/**
 * @file Cumle.cpp
 * @description Kelime listesini kurar ve cümleyi boşluklarıyla yazdırır.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 04.12.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#include "Cumle.h"

#include <ostream>

Cumle::KelimeDugumu::KelimeDugumu(Karakter ilkHarf)
    : sonundakiBosluk(0), sonraki(nullptr)
{
    kelime.ekle(ilkHarf);
}

Cumle::Cumle()
    : ilk(nullptr), son(nullptr), bastakiBosluk(0)
{
}

Cumle::~Cumle()
{
    while (ilk != nullptr) {
        KelimeDugumu* sonraki = ilk->sonraki;
        delete ilk;
        ilk = sonraki;
    }
}

void Cumle::karakterEkle(Karakter karakter)
{
    if (karakter.boslukMu()) {
        if (son == nullptr) {
            ++bastakiBosluk;
        } else {
            ++son->sonundakiBosluk;
        }
        return;
    }

    if (son != nullptr && son->sonundakiBosluk == 0) {
        son->kelime.ekle(karakter);
        return;
    }

    KelimeDugumu* yeni = new KelimeDugumu(karakter);
    if (son == nullptr) {
        ilk = yeni;
    } else {
        son->sonraki = yeni;
    }
    son = yeni;
}

void Cumle::yaz(std::ostream& cikti) const
{
    for (std::size_t i = 0; i < bastakiBosluk; ++i) {
        cikti.put(' ');
    }

    for (const KelimeDugumu* dugum = ilk; dugum != nullptr; dugum = dugum->sonraki) {
        dugum->kelime.yaz(cikti);
        for (std::size_t i = 0; i < dugum->sonundakiBosluk; ++i) {
            cikti.put(' ');
        }
    }
}
