#include <stdio.h>
#include <stdlib.h>

#define C_SU 4186.0

/* 3.2: En yüksek ve en düşük değeri bulan ortak fonksiyon (Sadece pointer aritmetiği) */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

/* 2.1. Isı Miktarı Deneyi */
void deney1_isiMiktari(const char **malzemeler, const double *c) {
    double m, dT;
    printf("Cismin kutlesini girin (kg): ");
    scanf("%lf", &m);
    printf("%s", (m < 0.0) ? "Uyari: Kutle negatif olamaz! Mutlak degeri alindi.\n" : "");
    m = (m < 0.0) ? -m : m;/* Negatif kütleyi engelle (Ternary zorunluluğu) */
 
    
    printf("Sicaklik degisimini girin (dT) (C): ");
    scanf("%lf", &dT);

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) { printf("Bellek ayrilamadi!\n"); return; }

    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = m * *(c + i) * dT;
        printf("%-10s : Q = %.2f J", *(malzemeler + i), *(sonuclar + i));
        if (dT < 0.0) printf(" (cisim isi verdi)");
        printf("\n");
    }
    printf("------------------------------------\n");

    int maxI, minI;
    enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
    printf("En yuksek : %s (%.2f J)\n", *(malzemeler + maxI), *(sonuclar + maxI));
    printf("En dusuk  : %s (%.2f J)\n", *(malzemeler + minI), *(sonuclar + minI));

    free(sonuclar);
}

/* 2.2. Sicaklik Degisimi Deneyi */
void deney2_sicaklikDegisimi(const char **malzemeler, const double *c) {
    double Q, m;
    printf("Cisme verilen/alinan isiyi girin (Q) (J): ");
    scanf("%lf", &Q);
    
    do {
        printf("Cismin kutlesini girin (m) (kg) [Sifir olamaz!]: ");
        scanf("%lf", &m);
        if (m == 0.0) printf("Uyari: Kutle sifir olamaz. Lutfen tekrar giriniz.\n");
    } while (m == 0.0);
    
    m = (m < 0.0) ? -m : m; 

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) { printf("Bellek ayrilamadi!\n"); return; }

    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = Q / (m * *(c + i));
        printf("%-10s : dT = %.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("------------------------------------\n");

    int maxI, minI;
    enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
    printf("En yuksek : %s (%.2f C)\n", *(malzemeler + maxI), *(sonuclar + maxI));
    printf("En dusuk  : %s (%.2f C)\n", *(malzemeler + minI), *(sonuclar + minI));

    free(sonuclar);
}

/* 2.3. Kutle Olcum Deneyi */
void deney3_kutleOlcum(const char **malzemeler, const double *rho) {
    double V;
    printf("Numunenin hacmini girin (V) (m3): ");
    scanf("%lf", &V);
    V = (V < 0.0) ? -V : V; 

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = *(rho + i) * V;
        printf("%-10s : m = %.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("------------------------------------\n");

    int maxI, minI;
    enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
    printf("En agir : %s (%.2f kg)\n", *(malzemeler + maxI), *(sonuclar + maxI));
    printf("En hafif: %s (%.2f kg)\n", *(malzemeler + minI), *(sonuclar + minI));

    free(sonuclar);
}

/* 2.4. Isi Sigasi Deneyi */
void deney4_isiSigasi(const char **malzemeler, const double *rho, const double *c) {
    double V, m;
    printf("Numunenin hacmini girin (V) (m3): ");
    scanf("%lf", &V);
    V = (V < 0.0) ? -V : V;

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        m = *(rho + i) * V; /* Once kutle bulunur */
        *(sonuclar + i) = m * *(c + i);
        printf("%-10s : C = %.2f J/K (m = %.2f kg)\n", *(malzemeler + i), *(sonuclar + i), m);
    }
    printf("------------------------------------\n");

    int maxI, minI;
    enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
    printf("En yuksek isi sigasi : %s (%.2f J/K)\n", *(malzemeler + maxI), *(sonuclar + maxI));
    printf("En dusuk isi sigasi  : %s (%.2f J/K)\n", *(malzemeler + minI), *(sonuclar + minI));

    free(sonuclar);
}

/* 2.5. Boyca Uzama Deneyi */
void deney5_boycaUzama(const char **malzemeler, const double *alpha) {
    double L0, dT;
    printf("Cubugun ilk boyunu girin (L0) (m): ");
    scanf("%lf", &L0);
    L0 = (L0 < 0.0) ? -L0 : L0;

    printf("Sicaklik degisimini girin (dT) (C): ");
    scanf("%lf", &dT);

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        double dL = L0 * *(alpha + i) * dT; 
        *(sonuclar + i) = dL * 1000.0; /* dL diziye mm cinsinden kaydedilir */
        double L_son = L0 + dL;
        printf("%-10s : dL = %.2f mm, L_son = %.6f m\n", *(malzemeler + i), *(sonuclar + i), L_son);
    }
    printf("------------------------------------\n");

    int maxI, minI;
    enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
    printf("En fazla uzama : %s (%.2f mm)\n", *(malzemeler + maxI), *(sonuclar + maxI));
    printf("En az uzama    : %s (%.2f mm)\n", *(malzemeler + minI), *(sonuclar + minI));

    free(sonuclar);
}

/* 2.6. Hacimce Genlesme Deneyi */
void deney6_hacimceGenlesme(const char **malzemeler, const double *alpha) {
    double V0, dT;
    printf("Cismin ilk hacmini girin (V0) (m3): ");
    scanf("%lf", &V0);
    V0 = (V0 < 0.0) ? -V0 : V0;

    printf("Sicaklik degisimini girin (dT) (C): ");
    scanf("%lf", &dT);

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        double dV_m3 = V0 * (3.0 * *(alpha + i)) * dT;
        *(sonuclar + i) = dV_m3 * 1000000.0; /* m3'u cm3'e cevir */
        printf("%-10s : dV = %.2f cm3\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("------------------------------------\n");

    int maxI, minI;
    enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
    printf("En yuksek genlesme : %s (%.2f cm3)\n", *(malzemeler + maxI), *(sonuclar + maxI));
    printf("En dusuk genlesme  : %s (%.2f cm3)\n", *(malzemeler + minI), *(sonuclar + minI));

    free(sonuclar);
}

/* 2.7. Isi Iletimi Deneyi */
void deney7_isiIletimi(const char **malzemeler, const double *k_iletkenlik) {
    double A, d, T1, T2;
    printf("Levhanin alanini girin (A) (m2): ");
    scanf("%lf", &A);
    A = (A < 0.0) ? -A : A;

    do {
        printf("Levhanin kalinligini girin (d) (m) : ");
        scanf("%lf", &d);
        if (d == 0.0) printf("Uyari: Kalinlik sifir olamaz.\n");
    } while (d == 0.0);
    d = (d < 0.0) ? -d : d;

    printf("Sicak tarafin sicakligini girin (T1) (C): "); scanf("%lf", &T1);
    printf("Soguk tarafin sicakligini girin (T2) (C): "); scanf("%lf", &T2);

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = (*(k_iletkenlik + i) * A * (T1 - T2)) / d;
        /* Negatif cikarsa akis ters yondedir, mutlak guc alinir */
        *(sonuclar + i) = (*(sonuclar + i) < 0.0) ? -(*(sonuclar + i)) : *(sonuclar + i);
        printf("%-10s : P = %.2f W\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("------------------------------------\n");

    int maxI, minI;
    enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
    printf("En yuksek isi iletimi : %s (%.2f W)\n", *(malzemeler + maxI), *(sonuclar + maxI));
    printf("En dusuk isi iletimi  : %s (%.2f W)\n", *(malzemeler + minI), *(sonuclar + minI));

    free(sonuclar);
}

/* 2.8. Isitici Suresi Deneyi */
void deney8_isiticiSuresi(const char **malzemeler, const double *c) {
    double m, dT, P;
    printf("Cismin kutlesini girin (m) (kg): ");
    scanf("%lf", &m);
    m = (m < 0.0) ? -m : m;

    do {
        printf("Istenen sicaklik ARTISINI girin (dT) (C) : ");
        scanf("%lf", &dT);
        if (dT < 0.0) printf("Uyari: Isitici sogutma yapamaz! Pozitif deger giriniz.\n");
    } while (dT < 0.0);

    do {
        printf("Isiticinin gucunu girin (P) (W) : ");
        scanf("%lf", &P);
        if (P == 0.0) printf("Uyari: Guc sifir olamaz.\n");
    } while (P == 0.0);
    P = (P < 0.0) ? -P : P;

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = (m * *(c + i) * dT) / P;
        int sure_dk = (int)(*(sonuclar + i)) / 60;
        int sure_sn = (int)(*(sonuclar + i)) % 60;
        printf("%-10s : t = %.2f s (%d dk : %d sn)\n", *(malzemeler + i), *(sonuclar + i), sure_dk, sure_sn);
    }
    printf("------------------------------------\n");

    int maxI, minI;
    enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
    printf("En uzun sure  : %s (%.2f s)\n", *(malzemeler + maxI), *(sonuclar + maxI));
    printf("En kisa sure  : %s (%.2f s)\n", *(malzemeler + minI), *(sonuclar + minI));

    free(sonuclar);
}

/* 2.9. Isil Denge (Kalorimetre) Deneyi */
void deney9_isilDenge(const char **malzemeler, const double *c) {
    double m1, T1, m2, T2;
    do {
        printf("Malzemenin kutlesi (m1) (kg): "); scanf("%lf", &m1);
        printf("Malzemenin sicakligi (T1) (C): "); scanf("%lf", &T1);
        printf("Suyun kutlesi (m2) (kg): "); scanf("%lf", &m2);
        printf("Suyun sicakligi (T2) (C): "); scanf("%lf", &T2);
        
        m1 = (m1 < 0.0) ? -m1 : m1;
        m2 = (m2 < 0.0) ? -m2 : m2;
        
        if (m1 == 0.0 && m2 == 0.0) {
            printf("Uyari: Iki kutle de ayni anda sifir olamaz (sifira bolme hatasi).\n");
        }
    } while (m1 == 0.0 && m2 == 0.0);

    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) return;

    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        *(sonuclar + i) = (m1 * *(c + i) * T1 + m2 * C_SU * T2) / (m1 * *(c + i) + m2 * C_SU);
        printf("%-10s : T_son = %.2f C  | ", *(malzemeler + i), *(sonuclar + i));
        
        if (T1 > T2) {
            printf("Malzeme isi verdi, su isi aldi.\n");
        } else if (T1 < T2) {
            printf("Malzeme isi aldi, su isi verdi.\n");
        } else {
            printf("Isi alisverisi olmadi.\n");
        }
    }
    printf("------------------------------------\n");

    int maxI, minI;
    enBuyukEnKucuk(sonuclar, 8, &maxI, &minI);
    printf("En yuksek denge sicakligi : %s (%.2f C)\n", *(malzemeler + maxI), *(sonuclar + maxI));
    printf("En dusuk denge sicakligi  : %s (%.2f C)\n", *(malzemeler + minI), *(sonuclar + minI));

    free(sonuclar);
}


int main() {
    /* Malzeme verileri (Sabit diziler, parallel yapida tutulmustur) */
    const char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"};
    double c[8] = {900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0};
    double rho[8] = {2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0};
    double alpha[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double k_iletkenlik[8] = {237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0};

    char muhendisAdi[100];
    int sicilNo;
    
    printf("========== LABORATUVAR SIMULASYONU ==========\n");
    printf("Muhendis Adi ve Soyadi : ");
    fgets(muhendisAdi, 100, stdin);
    // Satir sonu karakterini temizleme
    for (int i = 0; muhendisAdi[i] != '\0'; i++) {
        if (muhendisAdi[i] == '\n') muhendisAdi[i] = '\0';
    }
    
    printf("Laboratuvar Sicil No   : ");
    scanf("%d", &sicilNo);

    int secim = -1;
    int deneySayisi = 0;

    while (secim != 0) {
        printf("\n========== DENEY MENUSU ==========\n");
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
        printf("Lutfen bir deney seciniz: ");
        
        scanf("%d", &secim);

        if (secim == 0) {
            printf("\nSimulasyon sonlandiriliyor...\n");
            printf("Bu oturumda toplam %d deney yaptiniz. Iyi gunler!\n", deneySayisi);
            break;
        } else if (secim < 1 || secim > 9) {
            printf("\nHatali secim! Lutfen 0 ile 9 arasinda bir deger giriniz.\n");
            continue;
        }

        /* Deney Tutanagi Basligi */
        printf("\n========== DENEY TUTANAGI ==========\n");
        printf("Muhendis : %s\n", muhendisAdi);
        printf("Sicil No : %d\n", sicilNo);
        printf("Deney %d Secildi.\n", secim);
        
        switch (secim) {
            case 1: deney1_isiMiktari(malzemeler, c); break;
            case 2: deney2_sicaklikDegisimi(malzemeler, c); break;
            case 3: deney3_kutleOlcum(malzemeler, rho); break;
            case 4: deney4_isiSigasi(malzemeler, rho, c); break;
            case 5: deney5_boycaUzama(malzemeler, alpha); break;
            case 6: deney6_hacimceGenlesme(malzemeler, alpha); break;
            case 7: deney7_isiIletimi(malzemeler, k_iletkenlik); break;
            case 8: deney8_isiticiSuresi(malzemeler, c); break;
            case 9: deney9_isilDenge(malzemeler, c); break;
        }
        deneySayisi++;
    }

    return 0;
}
