/**
 * @file IkiliAramaAgaci.cpp
 * @description Sayıları ve bölen ağaçlarını tutar, yükseklik ile yaprak sayısını hesaplar.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 27.11.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#include "IkiliAramaAgaci.h"

#include <algorithm>

IkiliAramaAgaci::IkiliAramaAgaci()
    : kok(nullptr), agacYuksekligi(-1), enFazlaBolenYapragi(0)
{
}

IkiliAramaAgaci::~IkiliAramaAgaci()
{
    while (kok != nullptr) {
        if (kok->sol != nullptr) {
            // Sağ dönüşle sol alt ağacı silme sırasının önüne al.
            Dugum* solAltKok = kok->sol;
            kok->sol = solAltKok->sag;
            solAltKok->sag = kok;
            kok = solAltKok;
        } else {
            Dugum* silinecek = kok;
            kok = kok->sag;
            delete silinecek;
        }
    }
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
    int derinlik = 0;

    while (simdiki != nullptr) {
        if (deger == simdiki->deger) {
            return;
        }

        ebeveyn = simdiki;
        ++derinlik;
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

    agacYuksekligi = std::max(agacYuksekligi, derinlik);
    enFazlaBolenYapragi = std::max(enFazlaBolenYapragi, yeni->bolenler.yaprakSayisi());
}

int IkiliAramaAgaci::yukseklik() const
{
    return agacYuksekligi;
}

int IkiliAramaAgaci::enCokAvlYapragi() const
{
    return enFazlaBolenYapragi;
}

int IkiliAramaAgaci::temsilDegeri() const
{
    return yukseklik() + enCokAvlYapragi();
}
