/**
 * @file IkiliAramaAgaci.h
 * @description Sayıları tutan ikili arama ağacının bildirimleri.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 04.12.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#ifndef IKILI_ARAMA_AGACI_H
#define IKILI_ARAMA_AGACI_H

#include "AvlAgaci.h"

class IkiliAramaAgaci
{
public:
    IkiliAramaAgaci();
    ~IkiliAramaAgaci();

    IkiliAramaAgaci(const IkiliAramaAgaci&) = delete;
    IkiliAramaAgaci& operator=(const IkiliAramaAgaci&) = delete;

    void ekle(int deger);
    int yukseklik() const;
    int enCokAvlYapragi() const;
    int temsilDegeri() const;

private:
    struct Dugum
    {
        explicit Dugum(int sayi);

        int deger;
        Dugum* sol;
        Dugum* sag;
        AvlAgaci bolenler;
    };

    static int altAgacYuksekligi(const Dugum* dugum);
    static int enCokAvlYapragi(const Dugum* dugum);
    static void altAgaciSil(Dugum* dugum);

    Dugum* kok;
};

#endif
