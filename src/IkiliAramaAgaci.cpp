/**
 * @file IkiliAramaAgaci.cpp
 * @description Sayıları ve bölen ağaçlarını tutar, yükseklik ile yaprak sayısını hesaplar.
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

IkiliAramaAgaci::Dugum::Dugum(int sayi)
    : deger(sayi), sol(nullptr), sag(nullptr)
{
    int kucukBolen = 2;
    // Küçük bölen artarken çiftindeki büyük bölen azalır.
    for (; kucukBolen <= sayi / kucukBolen; ++kucukBolen) {
        if (sayi % kucukBolen == 0) {
            bolenler.ekle(sayi / kucukBolen);
        }
    }

    // Küçük bölenleri tersten ekle. Tam karede aynı böleni bir kez ekle.
    for (--kucukBolen; kucukBolen >= 2; --kucukBolen) {
        if (sayi % kucukBolen == 0 && kucukBolen != sayi / kucukBolen) {
            bolenler.ekle(kucukBolen);
        }
    }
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

    Dugum* yeni = new Dugum(deger);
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

int IkiliAramaAgaci::temsilDegeri() const
{
    return yukseklik() + enCokAvlYapragi();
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

int IkiliAramaAgaci::enCokAvlYapragi() const
{
    return enCokAvlYapragi(kok);
}

int IkiliAramaAgaci::enCokAvlYapragi(const Dugum* dugum)
{
    if (dugum == nullptr) {
        return 0;
    }

    const int solEnCok = enCokAvlYapragi(dugum->sol);
    const int sagEnCok = enCokAvlYapragi(dugum->sag);
    return std::max(dugum->bolenler.yaprakSayisi(), std::max(solEnCok, sagEnCok));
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
