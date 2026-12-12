#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <stdbool.h>

#define c_su 4186.0 // J/kg·K
const char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"};
const double ozgulIsi[8] = {900, 385, 450, 235, 129, 128, 523, 840}; //J/kg·K
const double ozkutle[8] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500}; //kg/m³
const double uzKatsayisi[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
//1/K //fonksiyon çagiramiyoruz derleme hatasi
const double iletkenlik[8] = {237, 401, 80, 429, 318, 35, 22, 1.0}; //W/m·K
const char *etiket[2][9] = {
    {"Q", "ΔT", "m", "C", "ΔL", "ΔV", "P", "t", "T_son"},
    {"", "", "", "", "L", "", "", "", ""}
};
//const char birim[9]={"J","°C","kg","J/K","mm","cm³","W","s","°C"};
const char *birim[2][9] = {
    {"J", "°C", "kg", "J/K", "mm", "cm³", "W", "s", "°C"},
    {"", "", "", "", "m", "", "", "dk:sn", ""}
};
char ad[50];
long long int sicilNumarasi;
int enBuyukYeri;
int enKucukYeri;
int sayac = 0;

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    int enbuyuk = 0;
    int enkucuk = 0;
    for (int i = 0; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + enbuyuk)) {
            enbuyuk = i;
        }
        if (*(sonuclar + i) < *(sonuclar + enkucuk))
            enkucuk = i;
    }
    *maxIndis = enbuyuk;
    *minIndis = enkucuk;
}

void tutanakBas() {
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", ad);
    printf("Sicil No : %lld\n", sicilNumarasi);
}

void tutanakSon(const char *malzemeAdlari[], const char *etiketler[][9], const char *birimler[][9], const double *dizi,
                int n) {
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        printf("%-10s : %s = %10.2lf %s\n", *(malzemeAdlari + i), *(*(etiketler + 0) + n), *(dizi + i),
               *(*(birimler + 0) + n));
    }
    printf("------------------------------------\n");
    enBuyukEnKucuk(dizi, 8, &enBuyukYeri, &enKucukYeri);
    printf("En yuksek  : %s (%.2lf %s)\n", *(malzemeAdlari + enBuyukYeri), *(dizi + enBuyukYeri),
           *(*(birimler + 0) + n));
    printf("En dusuk   : %s (%.2lf %s)\n", *(malzemeAdlari + enKucukYeri), *(dizi + enKucukYeri),
           *(*(birimler + 0) + n));
    printf("------------------------------------\n");
}

void tutanakSond5(const char *malzemeAdlari[], const char *etiketler[][9], const char *birimler[][9],
                  const double *dizi,
                  const double *dizi2, int n) {
    printf("------------------------------------\n");
    for (int j = 0; j < 8; j++) {
        printf("%-10s : %s = %10.2lf %s, %s = %.6lf %s\n",
               *(malzemeAdlari + j), *(*(etiketler + 0) + n), *(dizi + j), *(*(birimler + 0) + n),
               *(*(etiketler + 1) + n), *(dizi2 + j), *(*(birimler + 1) + n));
    }
    printf("------------------------------------\n");
    enBuyukEnKucuk(dizi, 8, &enBuyukYeri, &enKucukYeri);
    printf("En yuksek  : %s (%.2lf %s),  %s (%.6lf %s)\n", *(malzemeAdlari + enBuyukYeri), *(dizi + enBuyukYeri),
           *(*(birimler + 0) + n), *(*(etiketler + 1) + n), *(dizi2 + enBuyukYeri),
           *(*(birimler + 1) + n));
    printf("En dusuk   : %s (%.2lf %s), %s (%.6lf %s)\n", *(malzemeAdlari + enKucukYeri), *(dizi + enKucukYeri),
           *(*(birimler + 0) + n), *(*(etiketler + 1) + n), *(dizi2 + enKucukYeri),
           *(*(birimler + 1) + n));
    printf("------------------------------------\n");
}

void tutanakSond8(const char *malzemeAdlari[], const char *etiketler[][9], const char *birimler[][9],
                  const double *dizi,
                  int n) {
    //dizi saniye olarak geldi
    int *dk = (int *) calloc(8, sizeof(int));
    int *sn = (int *) calloc(8, sizeof(int));
    if (dk == NULL || sn == NULL) {
        printf("\nMemory allocation failed(NULL)");
        free(dk);
        free(sn);
        return;
    }
    for (int j = 0; j < 8; j++) {
        *(dk + j) = (int) (*(dizi + j)) / 60;
        *(sn + j) = (int) (*(dizi + j)) % 60;
    }
    printf("------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        printf("%-10s : %s = %10.2lf %s(%02d:%02d)\n", *(malzemeAdlari + i), *(*(etiketler + 0) + n), *(dizi + i),
               *(*(birimler + 0) + n), *(dk + i), *(sn + i));
    }
    printf("------------------------------------\n");
    enBuyukEnKucuk(dizi, 8, &enBuyukYeri, &enKucukYeri);
    printf("En yuksek  : %s (%.2lf %s(%02d:%02d))\n", *(malzemeAdlari + enBuyukYeri), *(dizi + enBuyukYeri),
           *(*(birimler + 0) + n), *(dk + enBuyukYeri), *(sn + enBuyukYeri));
    printf("En dusuk   : %s (%.2lf %s(%02d:%02d))\n", *(malzemeAdlari + enKucukYeri), *(dizi + enKucukYeri),
           *(*(birimler + 0) + n), *(dk + enKucukYeri), *(sn + enKucukYeri));
    free(dk);
    free(sn);
    printf("------------------------------------\n");
}

int deneyMenusu() {
    int secim;
    printf("1. Isi Miktari Deneyi\n");
    printf("2. Sicaklik Degisimi Deneyi\n");
    printf("3. Kutle Olcum Deneyi\n");
    printf("4. Isi Sigasi Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genlesme Deneyi\n");
    printf("7. Isi Iletimi Deneyi\n");
    printf("8. Isitici Suresi Deneyi\n");
    printf("9. Isil Denge (Kalorimetre) Deneyi\n");
    printf("Cikmak Icin 0'i Tuslayiniz!\n");
    printf("Hangi Deneyi Yapmak Istersiniz: ");
    scanf("%d", &secim);
    if (secim > 9 || secim < 0) {
        printf("\nOlmayan Bir Deney Secmeye Calistiniz.\n");
        printf("Tekrar Seciniz!\n\n");
        secim = deneyMenusu();
    }
    return secim;
}

void isiMiktariDeneyiHesaplama(const double *dizi, const double *m, const double *dT, double *Q) {
    for (int i = 0; i < 8; i++) {
        *(Q + i) = *m * *(dizi + i) * *dT;
    }
}

double isiMiktariDeneyi(const char *malzemeAdlari[], const char *etiketler[][9], const char *birimler[][9],
                        const double *dizi) {
    double m; //kg
    double dT; //ΔT, °C
    printf("\nCismin Kutlesini Giriniz(kg): ");
    scanf("%lf", &m);
    (m < 0) ? m = -m : m;
    printf("\nDeneydeki Sicaklik Degisimini Giriniz(°C): ");
    scanf("%lf", &dT);
    double *Q = (double *) calloc(8, sizeof(double));
    if (Q == NULL) {
        printf("\nMemory allocation failed(NULL)\n");
        return -1;
    }
    isiMiktariDeneyiHesaplama(dizi, &m, &dT, Q);
    tutanakBas();
    printf("Deney 1 : Isi Miktari (m = %.2lf kg, ΔT = %.2lf °C)\n", m, dT);
    tutanakSon(malzemeAdlari, etiketler, birimler, Q, 0);
    if (dT < 0)
        printf("Cisim Isi Verdi\n");
    printf("Bu Deneyde Her Malzeme Icin Degisen Tek Sey\n"
        "Ozgul Isi Ve Aluminyumun Ozgul Isisi Daha\n"
        "Yuksek Bu Yuzden Daha Cok Isi Degisimi \n"
        "Yasarken Kursunun Ozgul Isisi Daha Dusuk Bu\n"
        "Yuzden Kursun Daha Az Isi Degisimi Yasiyor.\n");
    free(Q);
    return 1;
}

void sicaklikDegisimiDeneyiHesaplama(const double *dizi, const double *Q, const double *m, double *dT) {
    for (int i = 0; i < 8; i++) {
        *(dT + i) = *Q / (*m * *(dizi + i));
    }
}

double sicaklikDegisimiDeneyi(const char *malzemeAdlari[], const char *etiketler[][9], const char *birimler[][9],
                              const double *dizi) {
    double Q; //Q, J
    double m; //kg
    printf("\nCisme Verilen Isi Degerini Giriniz(J): ");
    scanf("%lf", &Q);
    printf("\nCismin Kutlesini Giriniz(kg): ");
    scanf("%lf", &m);
    (m < 0) ? m = -m : m;
    bool problem;
    (m == 0) ? (problem = true) : (problem = false);
    while (problem) {
        printf("\nCismin Kutlesi 0 Olamaz!");
        printf("\nCismin Kutlesini Giriniz(kg): ");
        scanf("%lf", &m);
        (m < 0) ? m = -m : m;
        (m != 0) ? (problem = false) : (problem = true);
    }
    double *dT = (double *) calloc(8, sizeof(double));
    if (dT == NULL) {
        printf("\nMemory allocation failed(NULL)\n");
        return -1;
    }
    sicaklikDegisimiDeneyiHesaplama(dizi, &Q, &m, dT);
    tutanakBas();
    printf("Deney 2 : Cismin Sicakliginin Degisimi (m = %.2lf kg, Q = %.2lf J)\n", m, Q);
    tutanakSon(malzemeAdlari, etiketler, birimler, dT, 1);
    printf("Bu Deneyde Her Malzeme Icin Degisen Tek Sey\n"
        "Ozgul Isi Ve Ters Orantili Sekilde Etki\n"
        "Etmekte. Aluminyumun Ozgul Isisi Daha Buyuk\n"
        "Ve Bu Yuzden Sicaklik Degisimi Daha Az.\n"
        "Kursunun Ozgul Isisi Daha Dusuk Ve Bu Yuzden\n"
        "Kursunun Sicaklik Degisimi Daha Cok.\n");
    free(dT);
    return 1;
}

void kutleOlcumDeneyiHesaplama(const double *dizi, const double *hacim, double *m) {
    for (int i = 0; i < 8; i++) {
        *(m + i) = *hacim * *(dizi + i);
    }
}

double kutleOlcumDeneyi(const char *malzemeAdlari[], const char *etiketler[][9], const char *birimler[][9],
                        const double *dizi) {
    double hacim; //V, m³
    printf("\nNumunenin Hacmi(m³): ");
    scanf("%lf", &hacim);
    (hacim < 0) ? hacim = -hacim : hacim;
    double *m = (double *) calloc(8, sizeof(double));
    if (m == NULL) {
        printf("\nMemory allocation failed(NULL)");
        return -1;
    }
    kutleOlcumDeneyiHesaplama(dizi, &hacim, m);
    tutanakBas();
    printf("Deney 3 : Cismin Kutlesi (V = %.4lf m³)\n", hacim);
    tutanakSon(malzemeAdlari, etiketler, birimler, m, 2);
    printf("Bu Deneyde Her Malzeme Icin Degisen Tek Sey\n"
        "Ozkutle Ve Altinin Ozkutlesi En Buyuk. Bu\n"
        "Yuzden Kutlesi En Cok Ve Camin Ozkutlesi En\n"
        "Kucuk Ve Bu Yuzden Camin Kutlesi En Az.\n");
    free(m);
    return 1;
}

void isiSigasiDeneyiHesaplama(const double *dizi1, const double *dizi2, const double *hacim, double *C) {
    for (int i = 0; i < 8; i++) {
        *(C + i) = *hacim * *(dizi1 + i) * *(dizi2 + i);
    }
}

double isiSigasiDeneyi(const char *malzemeAdlari[], const char *etiketler[][9], const char *birimler[][9],
                       const double *dizi1, const double *dizi2) {
    double hacim; //V, m³
    printf("\nNumunenin Hacmi(m³): ");
    scanf("%lf", &hacim);
    (hacim < 0) ? hacim = -hacim : hacim;
    double *C = (double *) calloc(8, sizeof(double));
    if (C == NULL) {
        printf("\nMemory allocation failed(NULL)");
        return -1;
    }
    isiSigasiDeneyiHesaplama(dizi1, dizi2, &hacim, C);
    tutanakBas();
    printf("Deney 4 : Cismin Isi Sigasi (V = %.4lf m³)\n", hacim);
    tutanakSon(malzemeAdlari, etiketler, birimler, C, 3);
    printf("Bu Deneyde Her Malzeme Icin Degisen Seyler Ozkutle\n"
        "Ve Ozgul Isidir. Bu Yuzden Karsilastirirken Bu Ikisinin\n"
        "Carpimina Bakmamiz Lazim Ve En Yuksek Carpima Sahip Olan\n"
        "Demir Iken En Dusuk Carpima Sahip Olan Kursundur. Bu\n"
        "Nedenle Demir Sicakligini 1 Derece Arttirmak Icin En Cok\n"
        "Isiyi Isterken Kursun En Az Isiyi Ister.\n");
    free(C);
    return 1;
}

void boycaUzamaDeneyiHesaplama(const double *dizi, const double *ilkBoy, const double *dT, double *dL, double *L) {
    for (int i = 0; i < 8; i++) {
        *(dL + i) = *ilkBoy * 1000.00 * *(dizi + i) * *dT; //mm olarak
        *(L + i) = (*ilkBoy * 1000.00 + *(dL + i)) / 1000.00; //metreye donusum
    }
}

double boycaUzamaDeneyi(const char *malzemeAdlari[], const char *etiketler[][9], const char *birimler[][9],
                        const double *dizi) {
    double ilkBoy; //L₀, m
    double dT; //ΔT, °C
    printf("\nCubugun Ilk Boyu(m): ");
    scanf("%lf", &ilkBoy);
    (ilkBoy < 0) ? ilkBoy = -ilkBoy : ilkBoy;
    printf("\nSicaklik Degisimi(°C): ");
    scanf("%lf", &dT);
    double *dL = (double *) calloc(8, sizeof(double));
    double *L = (double *) calloc(8, sizeof(double));
    if (dL == NULL || L == NULL) {
        printf("\nMemory allocation failed(NULL)");
        free(dL);
        free(L);
        return -1;
    }
    boycaUzamaDeneyiHesaplama(dizi, &ilkBoy, &dT, dL, L);
    tutanakBas();
    printf("Deney 5 : Boyca Uzama (L₀ = %.2lf m, ΔT = %.2lf °C)\n", ilkBoy, dT);
    tutanakSond5(malzemeAdlari, etiketler, birimler, dL, L, 4);
    printf("Bu Deneyde Her Malzeme Icin Degisen Tek Sey Boyca\n"
        "Uzama Katsayisi Ve Kursunun Katsayisi En Buyuk. Bu\n"
        "Yuzden Boyca Degisimi En Cok Ve Titanyumun Katsayisi\n"
        "En Kucuk Ve Bu Yuzden Titanyumun Boyca Degisimi En Az.\n");
    free(dL);
    free(L);
    return 1;
}

void hacimceGenlesmeDeneyiHesaplama(const double *dizi, const double *hacim, const double *dT, double *dV) {
    for (int i = 0; i < 8; i++) {
        *(dV + i) = *hacim * 3 * *(dizi + i) * *dT * 1e6;
    }
}

double hacimceGenlesmeDeneyi(const char *malzemeAdlari[], const char *etiketler[][9], const char *birimler[][9],
                             const double *dizi) {
    double hacim; ////V₀, m³
    double dT; //ΔT, °C
    printf("\nCismin Ilk Hacmi(m³): ");
    scanf("%lf", &hacim);
    (hacim < 0) ? hacim = -hacim : hacim;
    printf("\nCismin Sicaklik Degisimi(°C): ");
    scanf("%lf", &dT);
    double *dV = (double *) calloc(8, sizeof(double));
    if (dV == NULL) {
        printf("\nMemory allocation failed(NULL)");
        return -1;
    }
    hacimceGenlesmeDeneyiHesaplama(dizi, &hacim, &dT, dV);
    tutanakBas();
    printf("Deney 6 : Hacimce Genlesme (V = %.4lf m³, ΔT = %.2lf °C)\n", hacim, dT);
    tutanakSon(malzemeAdlari, etiketler, birimler, dV, 5);
    printf("Bu Deneyde Her Malzeme Icin Degisen Tek Sey Boyca\n"
        "Uzama Katsayisinin 3 Kati Ve Bunun Nedeni Hacmin 3\n"
        "Boyutta Birden Genislemesi. Kursunun Katsayisi En Buyuk.\n"
        "Bu Yuzden Hacimce Degisimi En Cok Ve Titanyumun Katsayisi\n"
        "En Kucuk Ve Bu Yuzden Titanyumun Hacimce Degisimi En Az.\n");
    free(dV);
    return 1;
}

void isiIletimiDeneyiHesaplama(const double *dizi, const double *alan,
                               const double *kalinlik, const double *sicakTaraf,
                               const double *sogukTaraf, double *p) {
    for (int i = 0; i < 8; i++) {
        *(p + i) = (*(dizi + i) * *alan * (*sicakTaraf - *sogukTaraf)) / *kalinlik;
    }
}

double isiIletimiDeneyi(const char *malzemeAdlari[], const char *etiketler[][9], const char *birimler[][9],
                        const double *dizi) {
    double alan; //A, m²
    double kalinlik; //d, m
    double sicakTaraf; //T₁, °C
    double sogukTaraf; //T₂, °C
    printf("\nLevhanin Alani(m²): ");
    scanf("%lf", &alan);
    (alan < 0) ? alan = -alan : alan;
    printf("\nLevhanin Kalinligi(m): ");
    scanf("%lf", &kalinlik);
    (kalinlik < 0) ? kalinlik = -kalinlik : kalinlik;
    bool problem = false;
    (kalinlik == 0) ? (problem = true) : (problem = false);
    while (problem) {
        printf("\nLevhanin Kalinligi 0 Olamaz!");
        printf("\nLevhanin Kalinligi(m): ");
        scanf("%lf", &kalinlik);
        (kalinlik < 0) ? kalinlik = -kalinlik : kalinlik;
        (kalinlik != 0) ? (problem = false) : (problem = true);
    }
    printf("\nSicak Tarafin Sicakligi(°C): ");
    scanf("%lf", &sicakTaraf);
    printf("\nSoguk Tarafin Sicakligi(°C): ");
    scanf("%lf", &sogukTaraf);
    double *p = (double *) calloc(8, sizeof(double));
    if (p == NULL) {
        printf("\nMemory allocation failed(NULL)");
        return -1;
    }
    isiIletimiDeneyiHesaplama(dizi, &alan, &kalinlik, &sicakTaraf, &sogukTaraf, p);
    tutanakBas();
    printf("Deney 7 : Isi Iletimi (A = %.2lf m², d = %.4lf m, T₁ = %.2lf °C, T₂ = %.2lf °C)\n", alan, kalinlik,
           sicakTaraf, sogukTaraf);
    tutanakSon(malzemeAdlari, etiketler, birimler, p, 6);
    printf("Bu Deneyde Her Malzeme Icin Degisen Tek Sey Isi\n"
        "Iletkenligi Ve Gumusun Isi Iletkenligi En Buyuk.\n"
        "Bu Yuzden Birim Zamanda Aktarilan Isi En Cok Ve\n"
        "Camin Isi Iletkenligi En Kucuk Ve Bu Yuzden Camdan\n"
        "Birim Zamanda Aktarilan Isi En Az.\n");
    free(p);
    return 1;
}

void isiticiSuresiHesaplama(const double *dizi, const double *m, const double *dT, const double *guc, double *t) {
    for (int i = 0; i < 8; i++) {
        *(t + i) = (*m * *(dizi + i) * *dT) / *guc;
    }
}

double isiticiSuresi(const char *malzemeAdlari[], const char *etiketler[][9], const char *birimler[][9],
                     const double *dizi) {
    double m; //m, kg
    double dT; //ΔT, °C
    double guc; //P, W
    printf("\nCismin Kutlesi(kg): ");
    scanf(" %lf", &m);
    (m < 0) ? m = -m : m;
    printf("\nIstenen Sicaklik Artisi(°C): ");
    scanf(" %lf", &dT);
    bool problem2;
    (dT < 0) ? (problem2 = true) : (problem2 = false);
    while (problem2) {
        printf("\nIstenen Sicaklik Artisi 0 dan Kucuk Olamaz!");
        printf("\nIstenen Sicaklik Artisi(°C): ");
        scanf("%lf", &dT);
        (dT >= 0) ? (problem2 = false) : (problem2 = true);
    }
    printf("\nIsiticinin Gucu(W): ");
    scanf(" %lf", &guc);
    (guc < 0) ? guc = -guc : guc;
    bool problem;
    (guc == 0) ? (problem = true) : (problem = false);
    while (problem) {
        printf("\nIsiticinin Gucu 0 Olamaz!");
        printf("\nIsiticinin Gucu(W): ");
        scanf("%lf", &guc);
        (guc < 0) ? guc = -guc : guc;
        (guc != 0) ? (problem = false) : (problem = true);
    }
    double *t = (double *) calloc(8, sizeof(double));
    if (t == NULL) {
        printf("\nMemory allocation failed(NULL)");
        return -1;
    }
    isiticiSuresiHesaplama(dizi, &m, &dT, &guc, t);
    tutanakBas();
    printf("Deney 8 : Isitici Suresi (m = %.2lf kg, ΔT = %.2lf °C, P = %.2lf W)\n", m, dT, guc);
    tutanakSond8(malzemeAdlari, etiketler, birimler, t, 7);
    printf("Bu Deneyde Her Malzeme Icin Degisen Tek Sey Ozgul\n"
        "Isi Ve Aluminyumun Ozgul Isisi En Yuksek. Bu Yuzden\n"
        "Belirli Bir Sicaklik Artisi Icin Gereken Sure En Cok Ve\n"
        "Kursunun Ozgul Isisi En Dusuk Ve Bu Yuzden Kursunun\n"
        "Belirli Bir Sicaklik Artisi Icin Gereken Suresi En Az.\n");
    free(t);
    return 1;
}

void isilDengeDeneyiHesaplama(const double *dizi, const double *m1,
                              const double *T1, const double *m2,
                              const double *T2, double *dengeSicakligi) {
    for (int i = 0; i < 8; i++) {
        *(dengeSicakligi + i) = ((*m1 * *(dizi + i) * *T1) + (*m2 * c_su * *T2)) / (
                                    (*m1 * *(dizi + i)) + (*m2 * c_su));
    }
}

double isilDengeDeneyi(const char *malzemeAdlari[], const char *etiketler[][9], const char *birimler[][9],
                       const double *dizi) {
    double m1; //m₁, kg
    double T1; //T₁, °C
    double m2; //m₂, kg
    double T2; //T₂, °C
    printf("\nBirinci Cismin Kutlesi(kg): ");
    scanf("%lf", &m1);
    (m1 < 0) ? m1 = -m1 : m1;
    printf("\nBirinci Cismin Sicakligi(°C): ");
    scanf("%lf", &T1);
    printf("\nSuyun Kutlesi(kg): ");
    scanf("%lf", &m2);
    (m2 < 0) ? m2 = -m2 : m2;
    printf("\nSuyun Sicakligi(°C): ");
    scanf("%lf", &T2);
    bool problem;
    (m1 == 0 && m2 == 0) ? (problem = true) : (problem = false);
    while (problem) {
        printf("\nKutleler 0 Olamaz. Tekrar Giriniz.");
        printf("\nBirinci Cismin Kutlesi(kg): ");
        scanf("%lf", &m1);
        (m1 < 0) ? m1 = -m1 : m1;
        printf("\nSuyun Kutlesi(kg): ");
        scanf("%lf", &m2);
        (m2 < 0) ? m2 = -m2 : m2;
        (m1 == 0 && m2 == 0) ? (problem = true) : (problem = false);
    }
    double *dengeSicakligi = (double *) calloc(8, sizeof(double));
    if (dengeSicakligi == NULL) {
        printf("\nMemory allocation failed(NULL)");
        return -1;
    }
    isilDengeDeneyiHesaplama(dizi, &m1, &T1, &m2, &T2, dengeSicakligi);
    tutanakBas();
    printf("Deney 9 : Isil Denge (m₁ = %.2lf kg, T₁ = %.2lf °C, m₂ = %.2lf kg, T₂ = %.2lf °C)\n", m1, T1, m2, T2);
    tutanakSon(malzemeAdlari, etiketler, birimler, dengeSicakligi, 8);
    (T1 < T2)
        ? printf("\nMalzeme Isi Aldi, Su Isi Verdi")
        : (T1 == T2)
              ? printf("\nIsi Alisveris Olmadi")
              : printf("\nMalzeme Isi Verdi, Su Isi Aldi");
    printf("\nBu Deneyde Her Malzeme Icin Degisen Tek Sey\n"
        "Ozgul Isi. Bu Yuzden Ozgul Isisi En Yuksek Olan\n"
        "Aluminyum Denge Sicakligini Kendine Kuvvetli\n"
        "Bir Sekilde Ceker. Kursun Ise Ozgul Isisi En\n"
        "Dusuk Oldugu Icin Denge Sicakligini Daha\n"
        "Dusuk Kuvvetle Kendine Dogru Ceker.\n");
    free(dengeSicakligi);
    return 1;
}

void ozet(int sayac) {
    printf("Bu Oturumda Toplam %d Kere Deney Yapildi!\n", sayac);
}

int main() {
    //Windows.h kütüphanesini gerektiren command
    SetConsoleOutputCP(65001); //Terminalde utf-8 encoding icin gereken command
    char *p_ad = ad;
    long long int *p_sicilNumarasi = &sicilNumarasi;
    printf("Adinizi Giriniz: ");
    scanf(" %49[^\n]", p_ad);
    printf("Sicil Numaranizi Giriniz: ");
    scanf(" %lld", p_sicilNumarasi);
    printf("\n");
    bool kontrol = true;
    char tekrar;
    while (kontrol) {
        int secim;
        tekrar = 'a';
        while (tekrar != 'Y' && tekrar != 'y' && tekrar != 'N' && tekrar != 'n') {
            if (sayac == 0) {
                tekrar = 'Y';
            } else {
                printf("\nTekrar Deney Yapmak Istermisiniz?(Y/N): ");
                scanf(" %c", &tekrar); //
            }
            if (tekrar == 'Y' || tekrar == 'y')
                secim = deneyMenusu();
            else if (tekrar == 'N' || tekrar == 'n')
                secim = 0;
        }
        printf("\n");
        switch (secim) {
            case 1:
                isiMiktariDeneyi(malzemeler, etiket, birim, ozgulIsi);
                break;
            case 2:
                sicaklikDegisimiDeneyi(malzemeler, etiket, birim, ozgulIsi);
                break;
            case 3:
                kutleOlcumDeneyi(malzemeler, etiket, birim, ozkutle);
                break;
            case 4:
                isiSigasiDeneyi(malzemeler, etiket, birim, ozkutle, ozgulIsi);
                break;
            case 5:
                boycaUzamaDeneyi(malzemeler, etiket, birim, uzKatsayisi);
                break;
            case 6:
                hacimceGenlesmeDeneyi(malzemeler, etiket, birim, uzKatsayisi);
                break;
            case 7:
                isiIletimiDeneyi(malzemeler, etiket, birim, iletkenlik);
                break;
            case 8:
                isiticiSuresi(malzemeler, etiket, birim, ozgulIsi);
                break;
            case 9:
                isilDengeDeneyi(malzemeler, etiket, birim, ozgulIsi);
                break;
            case 0:
                ozet(sayac);
                kontrol = false;
                break;
            default:
                break;
        }
        sayac++;
    }
    return 0;
}
