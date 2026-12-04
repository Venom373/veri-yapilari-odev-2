/**
 * @file IkiliAramaAgaci.cpp
 * @description Sayı ekler, ağacın yüksekliğini bulur ve düğümleri temizler.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 04.12.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#include "IkiliAramaAgaci.h"

#include <algorithm>

IkiliAramaAgaci::IkiliAramaAgaci()
    : kok(nullptr)
{
}

IkiliAramaAgaci::~IkiliAramaAgaci()
{
    altAgaciSil(kok);
}

void IkiliAramaAgaci::ekle(int deger)
{
    Dugum* simdiki = kok;
    Dugum* ebeveyn = nullptr;

    while (simdiki != nullptr) {
        if (deger == simdiki->deger) {
            return;
        }

        ebeveyn = simdiki;
        if (deger < simdiki->deger) {
            simdiki = simdiki->sol;
        } else {
            simdiki = simdiki->sag;
        }
    }

    Dugum* yeni = new Dugum{deger, nullptr, nullptr};
    if (ebeveyn == nullptr) {
        kok = yeni;
    } else if (deger < ebeveyn->deger) {
        ebeveyn->sol = yeni;
    } else {
        ebeveyn->sag = yeni;
    }
}

int IkiliAramaAgaci::yukseklik() const
{
    return altAgacYuksekligi(kok);
}

int IkiliAramaAgaci::altAgacYuksekligi(const Dugum* dugum)
{
    if (dugum == nullptr) {
        return -1;
    }

    const int solYukseklik = altAgacYuksekligi(dugum->sol);
    const int sagYukseklik = altAgacYuksekligi(dugum->sag);
    return 1 + std::max(solYukseklik, sagYukseklik);
}

void IkiliAramaAgaci::altAgaciSil(Dugum* dugum)
{
    if (dugum == nullptr) {
        return;
    }

    altAgaciSil(dugum->sol);
    altAgaciSil(dugum->sag);
    delete dugum;
}
