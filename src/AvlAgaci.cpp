/**
 * @file AvlAgaci.cpp
 * @description AVL düğümlerini ekler, dengeler ve yapraklarını sayar.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 27.11.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#include "AvlAgaci.h"

#include <algorithm>

AvlAgaci::AvlAgaci()
    : kok(nullptr)
{
}

AvlAgaci::~AvlAgaci()
{
    altAgaciSil(kok);
}

void AvlAgaci::ekle(int deger)
{
    kok = altAgacaEkle(kok, deger);
}

int AvlAgaci::yaprakSayisi() const
{
    return yapraklariSay(kok);
}

int AvlAgaci::yukseklik(const Dugum* dugum)
{
    return dugum == nullptr ? -1 : dugum->yukseklik;
}

void AvlAgaci::yuksekligiGuncelle(Dugum* dugum)
{
    dugum->yukseklik = 1 + std::max(yukseklik(dugum->sol), yukseklik(dugum->sag));
}

int AvlAgaci::dengeFarki(const Dugum* dugum)
{
    return yukseklik(dugum->sol) - yukseklik(dugum->sag);
}

AvlAgaci::Dugum* AvlAgaci::solaDondur(Dugum* dugum)
{
    Dugum* yeniKok = dugum->sag;
    dugum->sag = yeniKok->sol;
    yeniKok->sol = dugum;

    yuksekligiGuncelle(dugum);
    yuksekligiGuncelle(yeniKok);
    return yeniKok;
}

AvlAgaci::Dugum* AvlAgaci::sagaDondur(Dugum* dugum)
{
    Dugum* yeniKok = dugum->sol;
    dugum->sol = yeniKok->sag;
    yeniKok->sag = dugum;

    yuksekligiGuncelle(dugum);
    yuksekligiGuncelle(yeniKok);
    return yeniKok;
}

AvlAgaci::Dugum* AvlAgaci::altAgacaEkle(Dugum* dugum, int deger)
{
    if (dugum == nullptr) {
        return new Dugum{deger, 0, nullptr, nullptr};
    }

    if (deger < dugum->deger) {
        dugum->sol = altAgacaEkle(dugum->sol, deger);
    } else if (deger > dugum->deger) {
        dugum->sag = altAgacaEkle(dugum->sag, deger);
    } else {
        return dugum;
    }

    yuksekligiGuncelle(dugum);
    const int fark = dengeFarki(dugum);

    if (fark > 1) {
        if (dengeFarki(dugum->sol) < 0) {
            dugum->sol = solaDondur(dugum->sol);
        }
        return sagaDondur(dugum);
    }

    if (fark < -1) {
        if (dengeFarki(dugum->sag) > 0) {
            dugum->sag = sagaDondur(dugum->sag);
        }
        return solaDondur(dugum);
    }

    return dugum;
}

int AvlAgaci::yapraklariSay(const Dugum* dugum)
{
    if (dugum == nullptr) {
        return 0;
    }
    if (dugum->sol == nullptr && dugum->sag == nullptr) {
        return 1;
    }
    return yapraklariSay(dugum->sol) + yapraklariSay(dugum->sag);
}

void AvlAgaci::altAgaciSil(Dugum* dugum)
{
    if (dugum == nullptr) {
        return;
    }

    altAgaciSil(dugum->sol);
    altAgaciSil(dugum->sag);
    delete dugum;
}
