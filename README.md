# Veri Yapıları 2. Ödev

Bu çalışma, `Data.txt` dosyasındaki satırları ikili arama ağacı ve AVL kullanarak bir cümleye dönüştürür. Aşağıdaki liste geliştirme planıdır.

- [x] İkili arama ağacı (BST). Sayıları giriş sırasıyla ekle. `7`, `20 18 65 4` ve `4 18 20 65` için yüksekliklerin sırasıyla 0, 2 ve 3 olduğunu kontrol et.
- [x] AVL. Ekleme ve dört dönüş durumunu dene. `20` için `10, 5, 4, 2` bölenlerini ekle ve 2 yaprak elde et. Asal sayıda 0 yaprak bekle.
- [x] Satır çözümleme. BST yüksekliği ile en büyük AVL yaprak sayısını topla. Örnek satırdan `E`, temsil değeri 32 olduğunda boşluk bekle.
- [x] Karakter, kelime ve cümle. Karakter ve kelimeleri kendi bağlı listelerinde tut. Son kelimeyi ve boşlukları çıktıda koru.
- [x] Dosya ve uçtan uca test. Örnek `Data.txt` ile videodaki çıktıyı karşılaştır. Büyük dosyayı ve dengesiz bir BST oluşturan sıralı girdiyi dene.
- [x] Teslim paketini hazırla. Windows'ta `mingw32-make` ile derleme ve örnek çıktı doğrulandı. PDF raporu ve ZIP düzeni kontrol edildi.

Her doğrulanan aşama, kısa bir açıklamayla ayrı bir commit olarak `main` dalına gönderilir.

## Derleme ve çalıştırma

Linux'ta proje klasöründen `make`, Windows'ta MinGW-w64 araçlarıyla aynı klasörden `mingw32-make` çalıştır. Varsayılan hedef önce derler, ardından programı başlatır.

| İşlem | Linux | Windows |
|---|---|---|
| Derle ve çalıştır | `make` | `mingw32-make` |
| Yalnızca derle | `make build` | `mingw32-make build` |
| Derleme çıktılarını temizle | `make clean` | `mingw32-make clean` |

Nesne dosyaları `lib/`, program ise `bin/` içine yazılır. Aynı proje dizinini iki işletim sisteminde kullanırsan ilk derlemede `make -B` veya `mingw32-make -B` ile kaynakları yeniden derle.

Program çalışma klasöründeki `Data.txt` dosyasını okur. Her dolu satır bir karakter üretir. Boş veya yalnız boşluk içeren satırlar atlanır. Geçersiz girdi olursa program satır numarasını bildirir. Garuda terminalinde çıktıyı gördükten sonra Enter ile kapatabilirsin.

## Geliştirme kontrollerini çalıştırma

Proje klasöründe BST, AVL, satır çözümleme ve cümle kontrollerini ayrı ayrı derleyip çalıştır.

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude tests/bst_kontrol.cpp src/IkiliAramaAgaci.cpp src/AvlAgaci.cpp -o /tmp/odev2-bst-kontrol
/tmp/odev2-bst-kontrol
g++ -std=c++17 -Wall -Wextra -Iinclude tests/avl_kontrol.cpp src/IkiliAramaAgaci.cpp src/AvlAgaci.cpp -o /tmp/odev2-avl-kontrol
/tmp/odev2-avl-kontrol
g++ -std=c++17 -Wall -Wextra -Iinclude tests/satir_kontrol.cpp src/IkiliAramaAgaci.cpp src/AvlAgaci.cpp src/Karakter.cpp -o /tmp/odev2-satir-kontrol
/tmp/odev2-satir-kontrol
g++ -std=c++17 -Wall -Wextra -Iinclude tests/cumle_kontrol.cpp src/Cumle.cpp src/Kelime.cpp src/Karakter.cpp -o /tmp/odev2-cumle-kontrol
/tmp/odev2-cumle-kontrol
```

## Son doğrulama

Teslim paketindeki kaynaklar `89f7c71` kaydına aittir. Windows çıktıları [MinGW-w64 testinden](https://github.com/Venom373/veri-yapilari-odev-2/actions/runs/47590794306) alındı. Örnek dosya ve 9.998 sıralı sayılık girdi bu ortamda geçti. Teslim ZIP'i açılıp dosya yapısı kontrol edildi ve çıkan kaynaklar Linux'ta yeniden derlendi.

## Teslim biçimi

- Son teslim 6 Aralık 2026 Pazar, 23.50 (Türkiye saati).
- C++ kaynakları `src` altında, başlıklar `include` altında. Her sınıfın başlık ve kaynak dosyası ayrı, metot gövdeleri kaynak dosyada. Hazır veya şablon veri yapısı kullanılmaz.
- Paket kökünde `Data.txt`, `makefile`, `benioku.txt` ve `src`, `include`, `lib`, `bin`, `doc` klasörleri bulunur. Rapor PDF, 1–2 sayfa ve en fazla 12 punto olur.
