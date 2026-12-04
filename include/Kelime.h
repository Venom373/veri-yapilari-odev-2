/**
 * @file Kelime.h
 * @description Bir kelimenin karakterlerini eklenme sırasına göre saklar.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 04.12.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#ifndef KELIME_H
#define KELIME_H

#include "Karakter.h"

#include <iosfwd>

class Kelime
{
public:
    Kelime();
    ~Kelime();

    Kelime(const Kelime&) = delete;
    Kelime& operator=(const Kelime&) = delete;

    void ekle(Karakter karakter);
    void yaz(std::ostream& cikti) const;

private:
    struct HarfDugumu
    {
        Karakter karakter;
        HarfDugumu* sonraki;
    };

    HarfDugumu* ilk;
    HarfDugumu* son;
};

#endif
