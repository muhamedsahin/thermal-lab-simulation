# Isıl Deney Simülasyonu

Bursa Teknik Üniversitesi, Bilgisayar Mühendisliği, **Algoritmalar ve Programlama** dersi proje ödevi (2026-2027 Güz).

Bir malzeme mühendisinin laboratuvarda **sekiz farklı malzeme** üzerinde yaptığı ısıl deneyleri taklit eden, sadece **C diliyle** yazılmış, **konsol tabanlı** bir simülasyondur. Grafik arayüz ya da harici kütüphane kullanılmaz.

**Hazırlayan:** Muhammed Fatih Şahin

## Özellikler

- Açılışta mühendisin adı ve laboratuvar sicil numarası alınır, çıktılar "Deney Tutanağı" başlığı altında sunulur.
- 9 deneyli bir menü vardır. Her deneyden sonra menüye dönülür, `0` ile program oturum özetini yazıp kapanır.
- Hesap, sekiz malzemenin her biri için ayrı yapılır ve alt alta yazdırılır.
- Her deneyin sonunda **en yüksek** ve **en düşük** sonucu veren malzeme belirtilir.
- Hatalı girişler (negatif değer, sıfıra bölme, menü dışı seçim, harf girişi) program çökmeden uyarıyla karşılanır.

## Malzemeler

Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam

Her malzeme için özgül ısı, özkütle, boyca uzama katsayısı ve ısı iletkenliği tanımlıdır. Suyun özgül ısısı sabit olarak `4186 J/kg·K` alınır. Tüm hesaplar SI birimleriyle yapılır.

## Deneyler

| # | Deney | Girdiler | Formül | Çıktı |
|---|---|---|---|---|
| 1 | Isı Miktarı | m, ΔT | Q = m·c·ΔT | Q (J) |
| 2 | Sıcaklık Değişimi | Q, m | ΔT = Q / (m·c) | ΔT (°C) |
| 3 | Kütle Ölçüm | V | m = ρ·V | m (kg) |
| 4 | Isı Sığası | V | C = ρ·V·c | C (J/K) |
| 5 | Boyca Uzama | L₀, ΔT | ΔL = L₀·α·ΔT, L = L₀ + ΔL | ΔL (mm), L (m) |
| 6 | Hacimce Genleşme | V₀, ΔT | ΔV = V₀·3α·ΔT | ΔV (cm³) |
| 7 | Isı İletimi | A, d, T₁, T₂ | P = k·A·(T₁ − T₂) / d | P (W) |
| 8 | Isıtıcı Süresi | m, ΔT, P | t = m·c·ΔT / P | t (s) ve dk:sn |
| 9 | Isıl Denge (Kalorimetre) | m₁, T₁, m₂, T₂ | T_son = (m₁·c·T₁ + m₂·c_su·T₂) / (m₁·c + m₂·c_su) | T_son (°C) |

## Derleme ve Çalıştırma

GCC ile:

```bash
gcc -Wall -o program program.c
./program
```

Windows'ta çalıştırmak için `./program` yerine `program.exe` kullanılır.

## Örnek Çıktı

```
Deney 1 : Isi Miktari (m = 1.00 kg, dT = 10.00 C)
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

## Kodun Yapısı

- **Veri:** Malzeme adları bir karakter dizisinde, özgül ısı, özkütle, boyca uzama katsayısı ve ısı iletkenliği dört ayrı `double` dizide tutulur. `struct` kullanılmaz, diziler aynı indis sırasını paylaşır (0 = Alüminyum, 7 = Cam).
- **Her deney ayrı bir fonksiyondur** (`deney1` ... `deney9`). Diziler ve girdiler fonksiyonlara pointer olarak gönderilir.
- **Pointer aritmetiği:** Dizi elemanlarına `*(c + i)` biçiminde erişilir.
- **Dinamik bellek:** Her deneyde 8 elemanlı sonuç dizisi `malloc` ile ayrılır, başarısızlık (`NULL`) kontrol edilir ve yazdırma bitince `free` ile serbest bırakılır.
- **Ortak fonksiyon:** `enBuyukEnKucuk` en yüksek ve en düşük sonuçlu malzemeyi tek yerde bulur. Eşitlikte indisi küçük olan seçilir.
- **Girdi doğrulama:** Negatif olamayacak değerler ternary operatörle (`?:`) mutlak değere çevrilir. Sıfıra bölme oluşturacak girişler için uyarı verilip değer yeniden istenir.

## Dosyalar

```
.
├── program.c    # Programın tüm kaynak kodu
└── README.md    # Bu dosya
```

## Kaynaklar ve Yardım

Projenin geliştirilmesinde ders notları ve ödev dokümanı kullanılmıştır. 
Kodun yazım sürecinde genel taslaklar el ile oluşturulmuştur mesela deney 1 gibi geriye kalan tekrar eden çoğu yazılım
ve dokümantasyonunda yapay zekâ aracı (Claude, Anthropic) yardımcı olarak kullanılmıştır.
