/**
 * @file avl_kontrol.cpp
 * @description AVL dönüşlerini ve BST düğümlerindeki bölen ağaçlarını sınar.
 * @course Veri Yapıları, 1. öğretim, B grubu
 * @assignment Ödev 2
 * @date 04.12.2026
 * @author Serhat Yıldız, serhat.yildiz6@ogr.sakarya.edu.tr
 */

#include "AvlAgaci.h"
#include "IkiliAramaAgaci.h"

#include <cassert>
#include <iostream>

int main()
{
    const int eklemeSiralari[][3] = {
        {30, 20, 10},
        {10, 20, 30},
        {30, 10, 20},
        {10, 30, 20}
    };

    for (const auto& sira : eklemeSiralari) {
        AvlAgaci avl;
        for (int sayi : sira) {
            avl.ekle(sayi);
        }
        assert(avl.yaprakSayisi() == 2);
    }

    IkiliAramaAgaci bst;
    bst.ekle(7);
    assert(bst.enCokAvlYapragi() == 0);

    bst.ekle(49);
    assert(bst.enCokAvlYapragi() == 1);

    bst.ekle(20);
    assert(bst.enCokAvlYapragi() == 2);

    std::cout << "GECTI: dort AVL donusu, asal sayi, tam kare ve en cok yaprak.\n";
}
