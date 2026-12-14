# Malzeme Mühendisliği Isıl Deney Laboratuvarı Simülasyonu

Bir malzeme mühendisinin laboratuvarda **8 farklı malzeme** üzerinde gerçekleştirdiği ısıl analiz süreçlerini taklit eden, saf C dili ile geliştirilmiş konsol tabanlı simülasyon uygulamasıdır. Her deneyin ardından sonuçlar, mühendis bilgileriyle birlikte düzenli bir **"Deney Tutanağı"** formatında listelenir ve en yüksek/en düşük sonucu veren malzemeler otomatik olarak raporlanır.

## Özellikler

- **9 Farklı Isıl Deney:**
  1. **Isı Miktarı Deneyi** ($Q = m \cdot c \cdot \Delta T$)
  2. **Sıcaklık Değişimi Deneyi** ($\Delta T = \frac{Q}{m \cdot c}$)
  3. **Kütle Ölçüm Deneyi** ($m = \rho \cdot V$)
  4. **Isı Sığası Deneyi** ($C = \rho \cdot V \cdot c$)
  5. **Boyca Uzama Deneyi** ($\Delta L = L_0 \cdot \alpha \cdot \Delta T$)
  6. **Hacimce Genleşme Deneyi** ($\Delta V = V_0 \cdot 3\alpha \cdot \Delta T$)
  7. **Isı İletimi Deneyi (Fourier Yasası)** ($P = \frac{k \cdot A \cdot (T_1 - T_2)}{d}$)
  8. **Isıtıcı Süresi Deneyi** ($t = \frac{m \cdot c \cdot \Delta T}{P}$)
  9. **Isıl Denge (Kalorimetre) Deneyi** ($T_{son} = \frac{m_1 \cdot c \cdot T_1 + m_2 \cdot c_{su} \cdot T_2}{m_1 \cdot c + m_2 \cdot c_{su}}$)
- **8 Standart Malzeme:** Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum ve Cam (oda sıcaklığı SI sabitleriyle).
- **Otomatik Analiz:** Her deneyde en yüksek ve en düşük değeri veren malzemelerin tek bir ortak fonksiyonla belirlenmesi.
- **Oturum Özeti:** Programdan `0` ile çıkıldığında o oturumda yapılan toplam deney sayısının raporlanması.

## Teknik Detaylar ve Kısıtlamalar

Proje, C dilinin bellek ve işaretçi (pointer) yönetimi yeteneklerini ön plana çıkaracak kurallarla geliştirilmiştir:

- **Saf Pointer Aritmetiği:** Dizi elemanlarına köşeli parantez (`[]`) yerine yalnızca pointer aritmetiği (`*(dizi + i)`) ile erişilir.
- **Dinamik Bellek Yönetimi:** Her deneyin sonuç dizisi `malloc` ile dinamik olarak ayrılır, `NULL` kontrolü yapılır ve işlem sonunda `free` ile serbest bırakılır.
- **Paralel Dizi Yapısı:** `struct` kullanılmadan, tüm malzeme özellikleri aynı indisli paralel dizilerde tutulur.
- **Girdi Doğrulama:**
  - Negatif olamayacak fiziksel büyüklükler (kütle, uzunluk, hacim, alan, kalınlık, güç) `if` veya `fabs` kullanılmadan **ternary operatör (`?:`)** ile mutlak değere çevrilir.
  - Sıfıra bölme hataları (`m = 0`, `d = 0`, `P = 0`, `m1 = m2 = 0`), geçersiz menü seçimleri ve ısıtıcı için negatif $\Delta T$ girişleri `do-while` döngüleriyle engellenir.

## Malzeme Sabitleri (SI Birimleri)

| İndis | Malzeme | Özgül Isı `c` (J/kg·K) | Özkütle `ρ` (kg/m³) | Uzama Katsayısı `α` (1/K) | Isı İletkenliği `k` (W/m·K) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0 | Alüminyum | 900 | 2700 | 23 × 10⁻⁶ | 237 |
| 1 | Bakır | 385 | 8960 | 17 × 10⁻⁶ | 401 |
| 2 | Demir | 450 | 7870 | 12 × 10⁻⁶ | 80 |
| 3 | Gümüş | 235 | 10490 | 19 × 10⁻⁶ | 429 |
| 4 | Altın | 129 | 19300 | 14 × 10⁻⁶ | 318 |
| 5 | Kurşun | 128 | 11340 | 29 × 10⁻⁶ | 35 |
| 6 | Titanyum | 523 | 4510 | 8.6 × 10⁻⁶ | 22 |
| 7 | Cam | 840 | 2500 | 9 × 10⁻⁶ | 1.0 |

*(Suyun özgül ısısı sabit olarak `C_SU = 4186 J/kg·K` alınmıştır.)*

## Kurulum ve Çalıştırma

Proje harici bir kütüphane gerektirmez; standart bir C derleyicisi (`gcc`, `clang` vb.) ile derlenebilir.

```bash
# Repoyu klonlayın
git clone [https://github.com/kullanici-adiniz/thermal-lab-simulation-c.git](https://github.com/kullanici-adiniz/thermal-lab-simulation-c.git)
cd thermal-lab-simulation-c

# Derleyin
gcc main.c -o lab_sim

# Çalıştırın (macOS / Linux)
./lab_sim

# Çalıştırın (Windows)
lab_sim.exe
```

## Örnek Çıktı

```text
========== DENEY TUTANAGI ==========
Muhendis : Ad Soyad
Sicil No : 12345
Deney 1 Secildi.
Cismin kutlesini girin (kg): 1
Sicaklik degisimini girin (dT) (C): 10
------------------------------------
Aluminyum  : Q = 9000.00 J
Bakir      : Q = 3850.00 J
Demir      : Q = 4500.00 J
Gumus      : Q = 2350.00 J
Altin      : Q = 1290.00 J
Kursun     : Q = 1280.00 J
Titanyum   : Q = 5230.00 J
Cam        : Q = 8400.00 J
------------------------------------
En yuksek : Aluminyum (9000.00 J)
En dusuk  : Kursun (1280.00 J)
```


