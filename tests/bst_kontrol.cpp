/**
 * @file bst_kontrol.cpp
 * @description İkili arama ağacının yüksekliğini farklı ekleme sıralarıyla sınar.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 04.12.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */
#include "IkiliAramaAgaci.h"

#include <iostream>

namespace {
bool yuksekligiKontrolEt(const char* etiket, const int* sayilar,
                         int adet, int beklenen)
{
    IkiliAramaAgaci agac;
    for (int i = 0; i < adet; ++i) {
        agac.ekle(sayilar[i]);
    }

    const int sonuc = agac.yukseklik();
    const bool gecti = sonuc == beklenen;
    std::cout << (gecti ? "GECTI " : "HATA  ") << etiket
              << " | beklenen " << beklenen << ", sonuc " << sonuc << '\n';
    return gecti;
}
}

int main()
{
    const int tekDugum[] = {7};
    const int ornekSira[] = {20, 18, 65, 4};
    const int artanSira[] = {4, 18, 20, 65};

    const bool tekDugumDogru = yuksekligiKontrolEt("7", tekDugum, 1, 0);
    const bool ornekSiraDogru = yuksekligiKontrolEt("20 18 65 4", ornekSira, 4, 2);
    const bool artanSiraDogru = yuksekligiKontrolEt("4 18 20 65", artanSira, 4, 3);

    return tekDugumDogru && ornekSiraDogru && artanSiraDogru ? 0 : 1;
}
