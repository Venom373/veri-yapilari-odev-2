/**
 * @file Cumle.h
 * @description Karakter akışını kelimelere ayırır ve boşlukları saklar.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 27.11.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#ifndef CUMLE_H
#define CUMLE_H

#include "Kelime.h"

#include <cstddef>
#include <iosfwd>

class Cumle
{
public:
    Cumle();
    ~Cumle();

    Cumle(const Cumle&) = delete;
    Cumle& operator=(const Cumle&) = delete;

    void karakterEkle(Karakter karakter);
    void yaz(std::ostream& cikti) const;

private:
    struct KelimeDugumu
    {
        explicit KelimeDugumu(Karakter ilkHarf);

        Kelime kelime;
        std::size_t sonundakiBosluk;
        KelimeDugumu* sonraki;
    };

    KelimeDugumu* ilk;
    KelimeDugumu* son;
    std::size_t bastakiBosluk;
};

#endif
