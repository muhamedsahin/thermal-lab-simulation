#include <stdio.h>
#include <stdlib.h>

#define C_SU 4186.0   /* suyun özgül ısısı (J/kg·K) */

const char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus",
                             "Altin", "Kursun", "Titanyum", "Cam"}; // Elimizdeki malzeme türleri


/*
     Malzemelerin genel özelik listeleri
     Deneyler için gerekli malzeme özelikleri bu listelerden alınacak
    
*/

double ozgulIsi[8]   = {900, 385, 450, 235, 129, 128, 523, 840};// Malzemelerin özgül ısısı
double ozkutle[8]    = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};// Malzemelerin öz kütlesi
double uzamaKat[8]   = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};// Malzemelerin uzama katsayısı
double isiIletken[8] = {237, 401, 80, 429, 318, 35, 22, 1.0};// Malzemelerin ısı iletkenlikleri


// Gelen sayı negatifse mutlak değerini alır
double pozitifAl(double x){
    
   return (x >= 0) ? x : -x;
}

/*
   Sonuçlar dizisi pointer mantığı ile adresi alınıyor 
   N değişkeni dizinin eleman sayısı oluyor
   max min indis ise dizideki en büyük ve en küçük elemanın indis değerlerini pointer(Bellek adresi) mantığı ile değiştiyor
*/
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    
    // Dizinin eleman sayısı kadar dolaşıyoruz for ile
    for (int i = 1; i < n; i++) {
        
        // En büyük indisi buluyor
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) *maxIndis = i;
        
        // En küçük indisi buluyor
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) *minIndis = i;
    }
}




/* ======================================================================
   DENEY 1: ISI MIKTARI
   ----------------------------------------------------------------------
   Amac    : Kütlesi m olan bir cismin sıcaklığı dT kadar değiştiğinde
             alınan ya da verilen ısı miktarını (Q) bulmak.
   Formül  : Q = m * c * dT            (1)
   Girdi   : m  -> cismin kütlesi (kg)
             dT -> sıcaklık değişimi (°C, 1 °C = 1 K farkı)
             c  -> özgül ısı dizisinin adresi (J/kg·K), 8 malzeme
   Çıktı   : Q (J), her malzeme için ayrı
   Fizik   : dT > 0 ise cisim ısı alır (Q pozitif), dT < 0 ise cisim ısı
             verir (Q negatif). Özgül ısısı büyük malzeme (Alüminyum)
             aynı kütle ve dT için daha çok ısı gerektirir.
   Özel    : dT negatifse "cisim ısı verdi" yazılır.
   ====================================================================== */
void deney1(const double *c, double m, double dT) {

    // Sonuçlar için 8 elemanlı (malzeme sayısı kadar) dizi ayır
    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {                       // bellek ayrılamadıysa
        printf("UYARI: Bellek ayrilamadi!\n"); // uyar ve fonksiyondan çık
        return;
    }

    // Her malzeme için Q = m * c * dT hesapla, sonucu diziye yaz
    // *(c + i): i. malzemenin özgül ısısı (c[i] yasak, pointer aritmetiği)
    for (int i = 0; i < 8; i++)
        *(sonuc + i) = m * *(c + i) * dT;

    // Tutanak başlığı
    printf("\nDeney 1 : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", m, dT);
    printf("------------------------------------\n");

    // Sekiz malzemenin sonucunu alt alta yazdır
    for (int i = 0; i < 8; i++)
        printf("%-10s : Q = %.2f J\n", *(malzemeler + i), *(sonuc + i));
    printf("------------------------------------\n");

    // Ortak fonksiyonla en yüksek ve en düşük sonucun indisini bul
    int mx, mn;
    enBuyukEnKucuk(sonuc, 8, &mx, &mn);
    printf("En yuksek : %s (%.2f J)\n", *(malzemeler + mx), *(sonuc + mx));
    printf("En dusuk  : %s (%.2f J)\n", *(malzemeler + mn), *(sonuc + mn));

    // Fiziksel yorum: dT negatifse cisim ısı vermiştir
    if (dT < 0)
        printf("Yorum: dT negatif, cisim isi verdi.\n");

    free(sonuc);                               // belleği geri ver
}

/* ======================================================================
   DENEY 2: SICAKLIK DEGISIMI
   ----------------------------------------------------------------------
   Amac    : Cisme verilen ısı (Q) ve kütle (m) biliniyorken sıcaklığın
             ne kadar değişeceğini (dT) bulmak. Deney 1'in tersidir.
   Formül  : dT = Q / (m * c)          (2)
   Girdi   : Q -> verilen ısı (J), negatif olabilir (ısı alınıyorsa)
             m -> kütle (kg), 0 olamaz
             c -> özgül ısı dizisinin adresi
   Çıktı   : dT (°C), her malzeme için ayrı
   Fizik   : Özgül ısısı küçük malzeme (Kurşun) aynı ısıyla daha çok
             ısınır, özgül ısısı büyük malzeme (Alüminyum) az ısınır.
   Özel    : m = 0 ise sıfıra bölme olur; bu kontrol değer alınırken
             main içinde yapılır (uyarı ver, yeniden iste).
   ====================================================================== */
void deney2(const double *c, double Q, double m) {

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("UYARI: Bellek ayrilamadi!\n");
        return;
    }

    // Her malzeme için dT = Q / (m * c) hesapla
    for (int i = 0; i < 8; i++)
        *(sonuc + i) = Q / (m * *(c + i));

    printf("\nDeney 2 : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", Q, m);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : dT = %.2f C\n", *(malzemeler + i), *(sonuc + i));
    printf("------------------------------------\n");

    int mx, mn;
    enBuyukEnKucuk(sonuc, 8, &mx, &mn);
    printf("En yuksek : %s (%.2f C)\n", *(malzemeler + mx), *(sonuc + mx));
    printf("En dusuk  : %s (%.2f C)\n", *(malzemeler + mn), *(sonuc + mn));

    free(sonuc);
}

/* ======================================================================
   DENEY 3: KUTLE OLCUM
   ----------------------------------------------------------------------
   Amac    : Aynı hacimdeki numunenin her malzeme için kütlesini bulmak.
   Formül  : m = rho * V               (3)
   Girdi   : V   -> numunenin hacmi (m³), negatifse mutlak değer alınır
             rho -> özkütle dizisinin adresi (kg/m³)
   Çıktı   : m (kg), her malzeme için ayrı
   Fizik   : Hacim aynı olsa da özkütlesi büyük malzeme daha ağırdır.
             Altın en ağır, Cam en hafif çıkar.
   Özel    : Yok.
   ====================================================================== */
void deney3(const double *rho, double V) {

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("UYARI: Bellek ayrilamadi!\n");
        return;
    }

    // Her malzeme için m = rho * V
    for (int i = 0; i < 8; i++)
        *(sonuc + i) = *(rho + i) * V;

    printf("\nDeney 3 : Kutle Olcum (V = %.4f m3)\n", V);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : m = %.2f kg\n", *(malzemeler + i), *(sonuc + i));
    printf("------------------------------------\n");

    int mx, mn;
    enBuyukEnKucuk(sonuc, 8, &mx, &mn);
    printf("En yuksek : %s (%.2f kg)\n", *(malzemeler + mx), *(sonuc + mx));
    printf("En dusuk  : %s (%.2f kg)\n", *(malzemeler + mn), *(sonuc + mn));

    free(sonuc);
}

/* ======================================================================
   DENEY 4: ISI SIGASI
   ----------------------------------------------------------------------
   Amac    : Numunenin sıcaklığını 1 K artırmak için gereken ısıyı
             (ısı sığası, C) bulmak.
   Formül  : C = rho * V * c           (4)
             (önce kütle m = rho * V, sonra C = m * c)
   Girdi   : V   -> hacim (m³), negatifse mutlak değer alınır
             rho -> özkütle dizisinin adresi
             c   -> özgül ısı dizisinin adresi
             (iki farklı malzeme dizisi birlikte kullanılır)
   Çıktı   : C (J/K), her malzeme için ayrı
   Fizik   : Isı sığası hem ağır (yoğun) hem de özgül ısısı büyük
             malzemede yüksektir. Özgül ısı ile ısı sığası farklıdır:
             biri birim kütle, diğeri tüm cisim içindir.
   Özel    : Yok.
   ====================================================================== */
void deney4(const double *rho, const double *c, double V) {

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("UYARI: Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < 8; i++) {
        double kutle = *(rho + i) * V;         // önce kütleyi bul
        *(sonuc + i) = kutle * *(c + i);       // sonra ısı sığası C = m * c
    }

    printf("\nDeney 4 : Isi Sigasi (V = %.4f m3)\n", V);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : C = %.2f J/K\n", *(malzemeler + i), *(sonuc + i));
    printf("------------------------------------\n");

    int mx, mn;
    enBuyukEnKucuk(sonuc, 8, &mx, &mn);
    printf("En yuksek : %s (%.2f J/K)\n", *(malzemeler + mx), *(sonuc + mx));
    printf("En dusuk  : %s (%.2f J/K)\n", *(malzemeler + mn), *(sonuc + mn));

    free(sonuc);
}

/* ======================================================================
   DENEY 5: BOYCA UZAMA
   ----------------------------------------------------------------------
   Amac    : Çubuğun sıcaklığı dT kadar değişince boyunun ne kadar
             uzayacağını (dL) ve son boyunu (L) bulmak.
   Formül  : dL = L0 * alfa * dT       (5)
             L  = L0 + dL
   Girdi   : L0   -> ilk boy (m), negatifse mutlak değer alınır
             dT   -> sıcaklık değişimi (°C)
             alfa -> boyca uzama katsayısı dizisinin adresi (1/K)
   Çıktı   : dL (mm, 2 basamak), L (m, 6 basamak)
   Fizik   : alfa büyük malzeme (Kurşun) daha çok uzar. Uzama çok küçük
             olduğu için dL milimetre yazılır, L ise 6 basamakla
             yazılır; 2 basamakta uzama görünmezdi.
   Özel    : Sonuç dizisine dL (mm) yazılır, en yüksek/en düşük
             malzeme dL'ye göre belirlenir.
   ====================================================================== */
void deney5(const double *alfa, double L0, double dT) {

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("UYARI: Bellek ayrilamadi!\n");
        return;
    }

    // dL = L0 * alfa * dT (metre), *1000 ile milimetreye çevir
    for (int i = 0; i < 8; i++)
        *(sonuc + i) = L0 * *(alfa + i) * dT * 1000.0;

    printf("\nDeney 5 : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", L0, dT);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        double L = L0 + *(sonuc + i) / 1000.0; // mm -> m, son boy L = L0 + dL
        printf("%-10s : dL = %.2f mm, L = %.6f m\n",
               *(malzemeler + i), *(sonuc + i), L);
    }
    printf("------------------------------------\n");

    int mx, mn;
    enBuyukEnKucuk(sonuc, 8, &mx, &mn);
    printf("En yuksek : %s (%.2f mm)\n", *(malzemeler + mx), *(sonuc + mx));
    printf("En dusuk  : %s (%.2f mm)\n", *(malzemeler + mn), *(sonuc + mn));

    free(sonuc);
}

/* ======================================================================
   DENEY 6: HACIMCE GENLESME
   ----------------------------------------------------------------------
   Amac    : Katı bir cismin sıcaklığı dT kadar değişince hacminin ne
             kadar değişeceğini (dV) bulmak.
   Formül  : dV = V0 * (3 * alfa) * dT (6)
   Girdi   : V0   -> ilk hacim (m³), negatifse mutlak değer alınır
             dT   -> sıcaklık değişimi (°C)
             alfa -> boyca uzama katsayısı dizisinin adresi (1/K)
   Çıktı   : dV (cm³), her malzeme için ayrı
   Fizik   : Katı ve izotrop (her yöne eşit genleşen) malzemede hacimce
             genleşme katsayısı yaklaşık 3 * alfa alınır, çünkü cisim üç
             boyutta da uzar.
   Özel    : Sonuç m³'ten cm³'e çevrilir (1 m³ = 1 000 000 cm³).
   ====================================================================== */
void deney6(const double *alfa, double V0, double dT) {

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("UYARI: Bellek ayrilamadi!\n");
        return;
    }

    // dV = V0 * 3 * alfa * dT (m³), *1e6 ile cm³'e çevir
    for (int i = 0; i < 8; i++)
        *(sonuc + i) = V0 * 3.0 * *(alfa + i) * dT * 1e6;

    printf("\nDeney 6 : Hacimce Genlesme (V0 = %.4f m3, dT = %.2f C)\n", V0, dT);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : dV = %.2f cm3\n", *(malzemeler + i), *(sonuc + i));
    printf("------------------------------------\n");

    int mx, mn;
    enBuyukEnKucuk(sonuc, 8, &mx, &mn);
    printf("En yuksek : %s (%.2f cm3)\n", *(malzemeler + mx), *(sonuc + mx));
    printf("En dusuk  : %s (%.2f cm3)\n", *(malzemeler + mn), *(sonuc + mn));

    free(sonuc);
}

/* ======================================================================
   DENEY 7: ISI ILETIMI
   ----------------------------------------------------------------------
   Amac    : Sıcak ve soğuk ortamı ayıran düz bir levhadan birim
             zamanda geçen ısıyı (güç, P) Fourier yasasıyla bulmak.
   Formül  : P = k * A * (T1 - T2) / d (7)
   Girdi   : A  -> levha alanı (m²), negatifse mutlak değer alınır
             d  -> levha kalınlığı (m), negatifse mutlak değer, 0 olamaz
             T1 -> sıcak taraf sıcaklığı (°C)
             T2 -> soğuk taraf sıcaklığı (°C)
             k  -> ısı iletkenliği dizisinin adresi (W/m·K)
   Çıktı   : P (W), her malzeme için ayrı
   Fizik   : İletkenliği yüksek malzeme (Gümüş, Bakır) ısıyı çok iyi
             geçirir, Cam gibi yalıtkan malzeme çok az geçirir.
             Kalınlık arttıkça geçen ısı azalır.
   Özel    : d = 0 ise sıfıra bölme olur; kontrol main içinde yapılır.
   ====================================================================== */
void deney7(const double *k, double A, double d, double T1, double T2) {

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("UYARI: Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < 8; i++)
        *(sonuc + i) = *(k + i) * A * (T1 - T2) / d;

    printf("\nDeney 7 : Isi Iletimi (A = %.2f m2, d = %.4f m, T1 = %.2f C, T2 = %.2f C)\n",
           A, d, T1, T2);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : P = %.2f W\n", *(malzemeler + i), *(sonuc + i));
    printf("------------------------------------\n");

    int mx, mn;
    enBuyukEnKucuk(sonuc, 8, &mx, &mn);
    printf("En yuksek : %s (%.2f W)\n", *(malzemeler + mx), *(sonuc + mx));
    printf("En dusuk  : %s (%.2f W)\n", *(malzemeler + mn), *(sonuc + mn));

    free(sonuc);
}

/* ======================================================================
   DENEY 8: ISITICI SURESI
   ----------------------------------------------------------------------
   Amac    : Kayıpsız çalışan bir ısıtıcının cismi dT kadar ısıtması
             için gereken süreyi (t) bulmak.
   Formül  : t = m * c * dT / P        (8)
             (ısıtıcının verdiği enerji P*t, cismin aldığı ısı m*c*dT'ye
              eşitlenir)
   Girdi   : m  -> kütle (kg), negatifse mutlak değer alınır
             dT -> istenen sıcaklık artışı (°C), NEGATİF OLAMAZ
             P  -> ısıtıcı gücü (W), negatifse mutlak değer, 0 olamaz
             c  -> özgül ısı dizisinin adresi
   Çıktı   : t (saniye) ve "dakika : saniye" biçimi
   Fizik   : Özgül ısısı büyük malzeme (Alüminyum) daha uzun sürede
             ısınır. Isıtıcı soğutma yapamaz, bu yüzden dT < 0 olmaz.
   Özel    : P = 0 ya da dT < 0 ise uyarı verilip değer yeniden istenir
             (kontrol main içinde yapılır).
   ====================================================================== */
void deney8(const double *c, double m, double dT, double P) {

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("UYARI: Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < 8; i++)
        *(sonuc + i) = m * *(c + i) * dT / P;

    printf("\nDeney 8 : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", m, dT, P);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        int toplam = (int)*(sonuc + i);        // süreyi tam saniyeye çevir
        // dakika = toplam / 60, kalan saniye = toplam % 60
        printf("%-10s : t = %.2f s (%d dk : %d sn)\n",
               *(malzemeler + i), *(sonuc + i), toplam / 60, toplam % 60);
    }
    printf("------------------------------------\n");

    int mx, mn;
    enBuyukEnKucuk(sonuc, 8, &mx, &mn);
    printf("En yuksek : %s (%.2f s)\n", *(malzemeler + mx), *(sonuc + mx));
    printf("En dusuk  : %s (%.2f s)\n", *(malzemeler + mn), *(sonuc + mn));

    free(sonuc);
}

/* ======================================================================
   DENEY 9: ISIL DENGE (KALORIMETRE)
   ----------------------------------------------------------------------
   Amac    : Sıcaklığı T1 olan m1 kütleli bir malzeme parçası, sıcaklığı
             T2 olan m2 kütleli suya atılınca ulaşılan denge sıcaklığını
             (Tson) bulmak. Kabın ısı alışverişi ve hal değişimi ihmal.
   Formül  : Tson = (m1*c*T1 + m2*c_su*T2) / (m1*c + m2*c_su)   (9)
             (Verilen ısı = alınan ısı: m1*c*(T1-Tson) = m2*c_su*(Tson-T2))
   Girdi   : m1 -> malzeme kütlesi (kg), negatifse mutlak değer alınır
             T1 -> malzeme sıcaklığı (°C)
             m2 -> su kütlesi (kg), negatifse mutlak değer alınır
             T2 -> su sıcaklığı (°C)
             c  -> özgül ısı dizisinin adresi, c_su = 4186 J/kg·K sabit
   Çıktı   : Tson (°C), her malzeme için ayrı
   Fizik   : Tson her zaman T1 ile T2 arasındadır. Sıcak olan ısı verir,
             soğuk olan ısı alır; sonunda sıcaklıklar eşitlenir.
   Özel    : m1 = m2 = 0 ise payda sıfır olur; kontrol main içinde.
             T1 > T2 : "malzeme ısı verdi, su ısı aldı"
             T1 < T2 : tersi, T1 = T2 : "ısı alışverişi olmadı".
   ====================================================================== */
void deney9(const double *c, double m1, double T1, double m2, double T2) {

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if (sonuc == NULL) {
        printf("UYARI: Bellek ayrilamadi!\n");
        return;
    }

    // Pay: toplam ısı enerjisi, payda: toplam ısı kapasitesi
    for (int i = 0; i < 8; i++)
        *(sonuc + i) = (m1 * *(c + i) * T1 + m2 * C_SU * T2)
                     / (m1 * *(c + i) + m2 * C_SU);

    printf("\nDeney 9 : Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg su, T2 = %.2f C)\n",
           m1, T1, m2, T2);
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++)
        printf("%-10s : Tson = %.2f C\n", *(malzemeler + i), *(sonuc + i));
    printf("------------------------------------\n");

    int mx, mn;
    enBuyukEnKucuk(sonuc, 8, &mx, &mn);
    printf("En yuksek : %s (%.2f C)\n", *(malzemeler + mx), *(sonuc + mx));
    printf("En dusuk  : %s (%.2f C)\n", *(malzemeler + mn), *(sonuc + mn));

    // Isı alışverişinin yönünü yorumla
    if (T1 > T2)
        printf("Yorum: malzeme isi verdi, su isi aldi.\n");
    else if (T1 < T2)
        printf("Yorum: malzeme isi aldi, su isi verdi.\n");
    else
        printf("Yorum: isi alisverisi olmadi.\n");

    free(sonuc);
}

/* ======================================================================
   YARDIMCI GIRIS FONKSIYONLARI
   ----------------------------------------------------------------------
   Amac: Klavyeden sayı alırken programın çökmemesi ve harf girilince
         sonsuz döngüye girmemesi için güvenli okuma yapmak.
   ====================================================================== */

// Girdi tamponunda kalan karakterleri satır sonuna kadar temizler
void tamponuTemizle(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

// Mesajı yazar, geçerli bir sayı girilene kadar tekrar sorar (negatif olabilir)
double okuDouble(const char *mesaj) {
    double x;
    printf("%s", mesaj);
    while (scanf("%lf", &x) != 1) {            // sayı okunamadıysa (harf vb.)
        tamponuTemizle();                      // hatalı girişi at
        printf("UYARI: Gecerli bir sayi girin! %s", mesaj);
    }
    tamponuTemizle();
    return x;
}

// Negatif olamayacak değerler (kütle, uzunluk, alan, hacim, kalınlık, güç):
// negatif girilirse ternary ile mutlak değere çevrilir
double okuPozitif(const char *mesaj) {
    return pozitifAl(okuDouble(mesaj));
}

// Sıfır olamayan değerler için: 0 girilirse uyarı verip yeniden ister
double okuSifirDisi(const char *mesaj, const char *uyari) {
    double x;
    do {
        x = okuPozitif(mesaj);
        if (x == 0)
            printf("UYARI: %s\n", uyari);
    } while (x == 0);
    return x;
}

// Menü seçimi için tam sayı okur, harf girilirse -1 döner (geçersiz seçim)
int okuSecim(void) {
    int s;
    if (scanf("%d", &s) != 1)
        s = -1;
    tamponuTemizle();
    return s;
}

// Menüyü ekrana yazdırır
void menuYazdir(void) {
    printf("\n============== DENEY MENUSU ==============\n");
    printf("1. Isi Miktari Deneyi\n");
    printf("2. Sicaklik Degisimi Deneyi\n");
    printf("3. Kutle Olcum Deneyi\n");
    printf("4. Isi Sigasi Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genlesme Deneyi\n");
    printf("7. Isi Iletimi Deneyi\n");
    printf("8. Isitici Suresi Deneyi\n");
    printf("9. Isil Denge (Kalorimetre) Deneyi\n");
    printf("0. Cikis\n");
    printf("==========================================\n");
    printf("Seciminiz: ");
}

/* ======================================================================
   MAIN
   ----------------------------------------------------------------------
   Akış: mühendis bilgisi -> menü -> deney seçimi -> değer girişi ->
         sekiz malzemede hesaplama -> sonuç -> menüye dön -> 0 ile çıkış
   ====================================================================== */
int main(void) {
    char ad[60];
    long long sicil;                           // 11 haneli numara int sinirini asar
    int secim;
    int deneySayisi = 0;                       // oturumda yapılan deney sayısı

    // Mühendis bilgisi (fgets ile boşluklu ad alınabilir)
    printf("Muhendis adi soyadi: ");
    if (fgets(ad, sizeof(ad), stdin) == NULL)
        ad[0] = '\0';
    for (int i = 0; ad[i] != '\0'; i++)        // satır sonu karakterini sil
        if (ad[i] == '\n') ad[i] = '\0';

    sicil = (long long)okuDouble("Laboratuvar sicil no: ");

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", ad);
    printf("Sicil No : %lld\n", sicil);

    // Ana menü döngüsü: kullanıcı 0 girene kadar sürer
    while (1) {
        menuYazdir();
        secim = okuSecim();

        if (secim == 0)                        // çıkış
            break;

        switch (secim) {

        case 1: {                              // Isı Miktarı: m, dT
            double m  = okuPozitif("Kutle m (kg): ");
            double dT = okuDouble("Sicaklik degisimi dT (C): ");
            deney1(ozgulIsi, m, dT);
            deneySayisi++;
            break;
        }

        case 2: {                              // Sıcaklık Değişimi: Q, m (m != 0)
            double Q = okuDouble("Verilen isi Q (J): ");
            double m = okuSifirDisi("Kutle m (kg): ",
                                    "Kutle sifir olamaz, tekrar girin!");
            deney2(ozgulIsi, Q, m);
            deneySayisi++;
            break;
        }

        case 3: {                              // Kütle Ölçüm: V
            double V = okuPozitif("Hacim V (m3): ");
            deney3(ozkutle, V);
            deneySayisi++;
            break;
        }

        case 4: {                              // Isı Sığası: V
            double V = okuPozitif("Hacim V (m3): ");
            deney4(ozkutle, ozgulIsi, V);
            deneySayisi++;
            break;
        }

        case 5: {                              // Boyca Uzama: L0, dT
            double L0 = okuPozitif("Ilk boy L0 (m): ");
            double dT = okuDouble("Sicaklik degisimi dT (C): ");
            deney5(uzamaKat, L0, dT);
            deneySayisi++;
            break;
        }

        case 6: {                              // Hacimce Genleşme: V0, dT
            double V0 = okuPozitif("Ilk hacim V0 (m3): ");
            double dT = okuDouble("Sicaklik degisimi dT (C): ");
            deney6(uzamaKat, V0, dT);
            deneySayisi++;
            break;
        }

        case 7: {                              // Isı İletimi: A, d (d != 0), T1, T2
            double A  = okuPozitif("Levha alani A (m2): ");
            double d  = okuSifirDisi("Levha kalinligi d (m): ",
                                     "Kalinlik sifir olamaz, tekrar girin!");
            double T1 = okuDouble("Sicak taraf T1 (C): ");
            double T2 = okuDouble("Soguk taraf T2 (C): ");
            deney7(isiIletken, A, d, T1, T2);
            deneySayisi++;
            break;
        }

        case 8: {                              // Isıtıcı Süresi: m, dT (>= 0), P (!= 0)
            double m  = okuPozitif("Kutle m (kg): ");
            double dT;
            do {
                dT = okuDouble("Istenen sicaklik artisi dT (C): ");
                if (dT < 0)
                    printf("UYARI: Isitici sogutamaz, dT negatif olamaz!\n");
            } while (dT < 0);
            double P = okuSifirDisi("Isitici gucu P (W): ",
                                    "Guc sifir olamaz, tekrar girin!");
            deney8(ozgulIsi, m, dT, P);
            deneySayisi++;
            break;
        }

        case 9: {                              // Isıl Denge: m1, T1, m2, T2 (m1, m2 ikisi birden 0 olamaz)
            double m1, m2;
            do {
                m1 = okuPozitif("Malzeme kutlesi m1 (kg): ");
                m2 = okuPozitif("Su kutlesi m2 (kg): ");
                if (m1 == 0 && m2 == 0)
                    printf("UYARI: m1 ve m2 ayni anda sifir olamaz, tekrar girin!\n");
            } while (m1 == 0 && m2 == 0);
            double T1 = okuDouble("Malzeme sicakligi T1 (C): ");
            double T2 = okuDouble("Su sicakligi T2 (C): ");
            deney9(ozgulIsi, m1, T1, m2, T2);
            deneySayisi++;
            break;
        }

        default:                               // menü dışı seçim (12, -3, harf...)
            printf("UYARI: Gecersiz secim! Lutfen 0-9 arasi bir sayi girin.\n");
        }
    }

    // Oturum özeti
    printf("\n========== OTURUM OZETI ==========\n");
    printf("Muhendis : %s (Sicil No: %lld)\n", ad, sicil);
    printf("Bu oturumda %d deney yapildi.\n", deneySayisi);
    printf("Gule gule!\n");

    return 0;
}
