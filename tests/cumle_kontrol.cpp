/**
 * @file cumle_kontrol.cpp
 * @description Son kelimenin ve farklı konumlardaki boşlukların çıktıda kaldığını sınar.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 27.11.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#include "Cumle.h"

#include <cassert>
#include <iostream>
#include <sstream>

int main()
{
    Cumle cumle;

    std::ostringstream bosCikti;
    cumle.yaz(bosCikti);
    assert(bosCikti.str().empty());

    cumle.karakterEkle(Karakter(32));
    cumle.karakterEkle(Karakter(32));
    std::ostringstream yalnizBosluklar;
    cumle.yaz(yalnizBosluklar);
    assert(yalnizBosluklar.str() == "  ");

    const int degerler[] = {0, 1, 32, 32, 2, 3};
    for (int deger : degerler) {
        cumle.karakterEkle(Karakter(deger));
    }
    std::ostringstream bosluksuzSon;
    cumle.yaz(bosluksuzSon);
    assert(bosluksuzSon.str() == "  AB  CD");

    cumle.karakterEkle(Karakter(32));
    std::ostringstream boslukluSon;
    cumle.yaz(boslukluSon);
    assert(boslukluSon.str() == "  AB  CD ");

    std::cout << "GECTI: son kelime ve tum bosluklar korundu.\n";
}
