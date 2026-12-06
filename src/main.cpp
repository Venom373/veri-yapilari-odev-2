/**
 * @file main.cpp
 * @description Data.txt dosyasındaki sayıları çözüp cümleyi ekrana yazar.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 06.12.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#include "Cumle.h"
#include "IkiliAramaAgaci.h"

#include <cctype>
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iostream>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace {
enum class SatirDurumu
{
    Bos,
    Hazir,
    Gecersiz
};

SatirDurumu satiriOku(std::istream& dosya, IkiliAramaAgaci& agac)
{
    bool agacaSayiEklendi = false;
    bool sayiOkunuyor = false;
    int sayi = 0;

    for (int karakter = dosya.get(); ; karakter = dosya.get()) {
        if (karakter >= '0' && karakter <= '9') {
            sayiOkunuyor = true;
            sayi = sayi * 10 + (karakter - '0');
            if (sayi > 9999) {
                return SatirDurumu::Gecersiz;
            }
            continue;
        }

        if (karakter != EOF && !std::isspace(karakter)) {
            return SatirDurumu::Gecersiz;
        }

        if (sayiOkunuyor) {
            if (sayi < 2) {
                return SatirDurumu::Gecersiz;
            }
            agac.ekle(sayi);
            agacaSayiEklendi = true;
            sayiOkunuyor = false;
            sayi = 0;
        }

        if (karakter == '\n' || karakter == EOF) {
            return agacaSayiEklendi ? SatirDurumu::Hazir : SatirDurumu::Bos;
        }
    }
}

void cikisTusunuBekle()
{
#ifdef _WIN32
    DWORD konsolModu = 0;
    if (GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &konsolModu)) {
        std::cout << "Cikmak icin bir tusa basin." << std::endl;
        _getch();
    }
#else
    if (isatty(STDIN_FILENO)) {
        std::cout << "Cikmak icin Enter'a basin." << std::endl;
        std::cin.get();
    }
#endif
}
}

int main()
{
    std::ifstream dosya("Data.txt");
    if (!dosya) {
        std::cerr << "Data.txt acilamadi. Programi Data.txt dosyasinin oldugu klasorden calistirin.\n";
        return 1;
    }

    Cumle cumle;
    for (std::size_t satirNo = 1; dosya; ++satirNo) {
        IkiliAramaAgaci agac;
        const SatirDurumu durum = satiriOku(dosya, agac);

        if (dosya.bad() || (dosya.fail() && !dosya.eof())) {
            std::cerr << "Data.txt okunurken bir hata olustu.\n";
            return 1;
        }
        if (durum == SatirDurumu::Gecersiz) {
            std::cerr << "Data.txt, satir " << satirNo
                      << ": 2 ile 9999 arasinda tam sayilar bekleniyor.\n";
            return 1;
        }
        if (durum == SatirDurumu::Hazir) {
            cumle.karakterEkle(Karakter(agac.temsilDegeri()));
        }
    }

    cumle.yaz(std::cout);
    std::cout << '\n';
    cikisTusunuBekle();
    return 0;
}
