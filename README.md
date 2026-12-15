# Malzemeler Üzerinde Deney Simülasyonu

Bursa Teknik Üniversitesi, Bilgisayar Mühendisliği Bölümü, **BLM111 Algoritmalar ve Programlama** dersi proje ödevi (2026-2027 Güz).

Bir malzeme mühendisinin laboratuvarda sekiz farklı malzeme üzerinde yaptığı ısıl deneyleri taklit eden, C dilinde yazılmış konsol tabanlı bir simülasyon. Program seçilen deney için değerleri kullanıcıdan alır, hesaplamayı sekiz malzemenin her biri için ayrı ayrı yapar ve sonuçları bir "deney tutanağı" düzeninde, en yüksek ve en düşük sonucu veren malzemeyle birlikte yazdırır.

## Deneyler

| No | Deney | Girdiler | Formül | Çıktı |
|---|---|---|---|---|
| 1 | Isı Miktarı | m, ΔT | Q = m·c·ΔT | Q (J) |
| 2 | Sıcaklık Değişimi | Q, m | ΔT = Q / (m·c) | ΔT (°C) |
| 3 | Kütle Ölçümü | V | m = ρ·V | m (kg) |
| 4 | Isı Sığası | V | C = ρ·V·c | C (J/K) |
| 5 | Boyca Uzama | L₀, ΔT | ΔL = L₀·α·ΔT | ΔL (mm), L (m) |
| 6 | Hacimce Genleşme | V₀, ΔT | ΔV = V₀·3α·ΔT | ΔV (cm³) |
| 7 | Isı İletimi | A, d, T₁, T₂ | P = k·A·(T₁ − T₂) / d | P (W) |
| 8 | Isıtıcı Süresi | m, ΔT, P | t = m·c·ΔT / P | t (s ve dk:sn) |
| 9 | Isıl Denge (Kalorimetre) | m₁, T₁, m₂, T₂ | T_son = (m₁·c·T₁ + m₂·c_su·T₂) / (m₁·c + m₂·c_su) | T_son (°C) |

Malzemeler: Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum ve Cam. 
Her malzemenin özgül ısısı, özkütlesi, boyca uzama katsayısı ve ısı iletkenliği aynı indisli paralel dizilerde tutulur.

## Özellikler

- Her deney ayrı bir fonksiyonda; okuma ve hesaplama işleri ayrı fonksiyonlara bölünmüş durumda. Diziler ve kullanıcı değerleri fonksiyonlara pointer olarak gönderiliyor.
- Dizi elemanlarına yalnızca pointer aritmetiğiyle erişiliyor (`*(dizi + i)`).
- Her deneyde sonuç dizisi `calloc` ile ayrılıyor, NULL kontrolü yapılıyor ve iş bitince bellek `free` ile serbest bırakılıyor.
- Negatif kütle, uzunluk, alan, hacim, kalınlık ve güç değerleri ternary operatörle mutlak değere çevriliyor.
- Sıfıra bölmeye yol açacak girişlerde ve menü dışı seçimlerde uyarı verilip değer yeniden isteniyor.
- Her tutanağın altında sonucun fiziksel nedenini açıklayan bir yorum satırı bulunuyor.
- Oturum kapatıldığında yapılan deney sayısı özet olarak yazdırılıyor.

## Derleme ve Çalıştırma

Program **Windows** için yazılmıştır. Özel karakterlerin (Δ, °, ³) terminalde doğru görünmesi için `windows.h` kütüphanesindeki `SetConsoleOutputCP(65001)` fonksiyonu kullanılmaktadır.

GCC (MinGW) ile:

```bash
gcc main.c -o deney.exe
deney.exe
```

CLion ile: Projeyi açıp yapılandırmayı seçin ve Run düğmesine basın.

## Örnek Çıktı

```
========== DENEY TUTANAGI ==========
Muhendis : Heysem Sengul
Sicil No : 12345
Deney 1 : Isi Miktari (m = 1.50 kg, ΔT = 5.00 °C)
------------------------------------
Aluminyum  : Q =    6750.00 J
Bakir      : Q =    2887.50 J
Demir      : Q =    3375.00 J
Gumus      : Q =    1762.50 J
Altin      : Q =     967.50 J
Kursun     : Q =     960.00 J
Titanyum   : Q =    3922.50 J
Cam        : Q =    6300.00 J
------------------------------------
En yuksek  : Aluminyum (6750.00 J)
En dusuk   : Kursun (960.00 J)
------------------------------------
```

## Dosyalar

| Dosya | İçerik |
|---|---|
| `main.c` | Programın kaynak kodu |
| `README.md` | Bu tanıtım dosyası |

## Hazırlayan

Heysem Şengül, 25360859064, Bilgisayar Mühendisliği 1. şube (bireysel çalışma)

Projede Claude, kodu yönergeyle karşılaştırma ve raporlama aşamalarında yardım alınmıştır. Ayrıntılar proje raporundaki yardım beyanında yer almaktadır.
