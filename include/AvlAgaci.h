/**
 * @file AvlAgaci.h
 * @description Bölenleri tutan dengeli ikili arama ağacının bildirimleri.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 27.11.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#ifndef AVL_AGACI_H
#define AVL_AGACI_H

class AvlAgaci
{
public:
    AvlAgaci();
    ~AvlAgaci();

    AvlAgaci(const AvlAgaci&) = delete;
    AvlAgaci& operator=(const AvlAgaci&) = delete;

    void ekle(int deger);
    int yaprakSayisi() const;

private:
    struct Dugum
    {
        int deger;
        int yukseklik;
        Dugum* sol;
        Dugum* sag;
    };

    static int yukseklik(const Dugum* dugum);
    static void yuksekligiGuncelle(Dugum* dugum);
    static int dengeFarki(const Dugum* dugum);
    static Dugum* solaDondur(Dugum* dugum);
    static Dugum* sagaDondur(Dugum* dugum);
    static Dugum* altAgacaEkle(Dugum* dugum, int deger);
    static int yapraklariSay(const Dugum* dugum);
    static void altAgaciSil(Dugum* dugum);

    Dugum* kok;
};

#endif
