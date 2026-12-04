/**
 * @file satir_kontrol.cpp
 * @description BST satır hesabını ve karakter dönüşümünün sınırlarını sınar.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 04.12.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#include "IkiliAramaAgaci.h"
#include "Karakter.h"

#include <cassert>
#include <iostream>
#include <stdexcept>

int main()
{
    IkiliAramaAgaci agac;
    assert(agac.temsilDegeri() == -1);

    const int sayilar[] = {20, 18, 65, 4};
    for (int sayi : sayilar) {
        agac.ekle(sayi);
    }
    assert(agac.temsilDegeri() == 4);
    assert(Karakter(agac.temsilDegeri()).deger() == 'E');

    assert(Karakter(0).deger() == 'A');
    assert(Karakter(25).deger() == 'Z');
    assert(Karakter(26).deger() == 'A');
    assert(Karakter(31).deger() == 'F');
    assert(Karakter(32).boslukMu());
    assert(Karakter(33).deger() == 'H');
    assert(Karakter(58).deger() == 'G');

    try {
        const Karakter gecersiz(-1);
        (void)gecersiz;
        return 1;
    } catch (const std::invalid_argument&) {
        std::cout << "GECTI: satir hesabi, harf, bosluk ve gecersiz deger.\n";
    }
}
