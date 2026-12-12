#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0

const char *malzemeler[MALZEME_SAYISI] = {
    "Aluminyum",
    "Bakir",
    "Demir",
    "Gumus",
    "Altin",
    "Kursun",
    "Titanyum",
    "Cam"   };

/* özgül ýsý */
double c[MALZEME_SAYISI] = {
    900, 385, 450, 235, 129, 128, 523, 840
};

/* özkütle */
double d[MALZEME_SAYISI] = {
    2700, 8960, 7870, 10490,
    19300, 11340, 4510, 2500
};

/* uzama katsayýsý(boyca) */
double a[MALZEME_SAYISI] = {
    23e-6, 17e-6, 12e-6, 19e-6,
    14e-6, 29e-6, 8.6e-6, 9e-6
};

/* ýsý iletkenliði */
double k[MALZEME_SAYISI] = {
    237, 401, 80, 429, 318, 35, 22, 1.0
};


void enBuyukEnKucuk(
    const double *sonuclar,
    int n,
    int *maxIndis,
    int *minIndis
) {
    int i;

    *maxIndis = 0;
    *minIndis = 0;

    for (i = 1; i < n; i++) {

        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }

        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}


void isiMiktariDeneyi(
    const double *c,
    const char * const *malzemeler,
    const char *muhendis,
    const char *sicil,
    int *deneySayisi
) {
    double m, deltaT;
    double *sonuclar;
    int i;
    int maxIndis, minIndis;

    printf("\n== ISI MIKTARI DENEYI ==\n");

    do {
        printf("Cismin kutlesini (kg) giriniz: ");

        if (scanf("%lf", &m) != 1) {
            printf("Hatali giris! Sayisal deger giriniz.\n");

            while (getchar() != '\n');
            continue;
        }

        m = (m < 0) ? -m : m;

        break;

    } while (1);

    do {
        printf("Sicaklik degisimini (C) giriniz: ");

        if (scanf("%lf", &deltaT) != 1) {
            printf("Hatali giris! Sayisal deger giriniz.\n");

            while (getchar() != '\n');
            continue;
        }

        break;

    } while (1);

    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayirma hatasi!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {

        *(sonuclar + i) = m * (*(c + i)) * deltaT;

    }

    enBuyukEnKucuk(
        sonuclar,
        MALZEME_SAYISI,
        &maxIndis,
        &minIndis
    );

    printf(" DENEY TUTANAGI \n");
    printf("=========================\n");

    printf("Muhendis : %s", muhendis);
    printf("Sicil No : %s", sicil);

    printf("Deney 1 : Isi Miktari\n");
    printf("Kutle : %.2f kg\n", m);
    printf("Sicaklik Degisimi : %.2f C\n", deltaT);

    printf("------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {

        printf("%-12s : Q = %.2f J\n",
               *(malzemeler + i),
               *(sonuclar + i));
    }

    printf("------------------------------\n");

    printf("En yuksek : %s (%.2f J)\n",
           *(malzemeler + maxIndis),
           *(sonuclar + maxIndis));

    printf("En dusuk  : %s (%.2f J)\n",
           *(malzemeler + minIndis),
           *(sonuclar + minIndis));

    if (deltaT < 0) {
        printf("\nYorum: Cisim isi verdi.\n");
    }
    else if (deltaT > 0) {
        printf("\nYorum: Cisim isi aldi.\n");
    }
    else {
        printf("\nYorum: Isi alisverisi olmadi.\n");
    }

    (*deneySayisi)++;

    free(sonuclar);
}

void sicaklikDegisimiDeneyi(
    const double *c,
    const char * const *malzemeler,
    const char *muhendis,
    const char *sicil,
    int *deneySayisi
) {
    double Q, m;
    double *sonuclar;
    int i;
    int maxIndis, minIndis;

    printf("\n== SICAKLIK DEGISIMI DENEYI ==\n");

    do {
        printf("Verilen isi miktarini (J) giriniz: ");

        if (scanf("%lf", &Q) != 1) {
            printf("Hatali giris! Sayisal deger giriniz.\n");
            while (getchar() != '\n');
            continue;   }
        break;

    } while (1);

    do {
        printf("Cismin kutlesini (kg) giriniz: ");

        if (scanf("%lf", &m) != 1) {
            printf("Hatali giris! Sayisal deger giriniz.\n");
            while (getchar() != '\n');
            continue;
        }

        m = (m < 0) ? -m : m;

        if (m == 0) {
            printf("Kutle sifir olamaz! Tekrar giriniz.\n");
            continue;
        }

        break;

    } while (1);

    sonuclar = (double *)malloc(
        MALZEME_SAYISI * sizeof(double)
    );

    if (sonuclar == NULL) {
        printf("Bellek ayirma hatasi!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {

        *(sonuclar + i) = Q / (m * (*(c + i)));
}
        enBuyukEnKucuk(
        sonuclar,
        MALZEME_SAYISI,
        &maxIndis,
        &minIndis
    );

    printf("  DENEY TUTANAGI\n");
    printf("==================\n");

    printf("Muhendis : %s", muhendis);
    printf("Sicil No : %s", sicil);

    printf("Deney 2 : Sicaklik Degisimi\n");
    printf("Isi Miktari : %.2f J\n", Q);
    printf("Kutle : %.2f kg\n", m);

    printf("--------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {

        printf("%-12s : Delta T = %.2f C\n",
               *(malzemeler + i),
               *(sonuclar + i));    }

    printf("-----------------\n");

    printf("En yuksek : %s (%.2f C)\n",
           *(malzemeler + maxIndis),
           *(sonuclar + maxIndis));

    printf("En dusuk  : %s (%.2f C)\n",
           *(malzemeler + minIndis),
           *(sonuclar + minIndis));

    printf("==================\n");

    (*deneySayisi)++;

    free(sonuclar);
}

void kutleOlcumDeneyi(
    const double *rho,
    const char * const *malzemeler,
    const char *muhendis,
    const char *sicil,
    int *deneySayisi
) {
    double V;
    double *sonuclar;
    int i;
    int maxIndis, minIndis;

    printf("\n== KUTLE OLCUM DENEYI ==\n");

    do {
        printf("Numune hacmini (m3) giriniz: ");

        if (scanf("%lf", &V) != 1) {
            printf("Hatali giris! Sayisal deger giriniz.\n");
            while (getchar() != '\n');
            continue;
        }

        V = (V < 0) ? -V : V;

        break;

    } while (1);

    sonuclar = (double *)malloc(
        MALZEME_SAYISI * sizeof(double)
    );

    if (sonuclar == NULL) {
        printf("Bellek ayirma hatasi!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {

        *(sonuclar + i) = (*(rho + i)) * V;

    }
    enBuyukEnKucuk(
        sonuclar,
        MALZEME_SAYISI,
        &maxIndis,
        &minIndis
    );

    printf("    DENEY TUTANAGI\n");
    printf("======================\n");

    printf("Muhendis : %s", muhendis);
    printf("Sicil No : %s", sicil);

    printf("Deney 3 : Kutle Olcum\n");
    printf("Numune Hacmi : %.2f m3\n", V);

    printf("-----------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {

        printf("%-12s : m = %.2f kg\n",
               *(malzemeler + i),
               *(sonuclar + i));    }

    printf("------------------------\n");

    printf("En yuksek : %s (%.2f kg)\n",
           *(malzemeler + maxIndis),
           *(sonuclar + maxIndis));

    printf("En dusuk  : %s (%.2f kg)\n",
           *(malzemeler + minIndis),
           *(sonuclar + minIndis));

    printf("==========================\n");

    (*deneySayisi)++;

    free(sonuclar);
}

void isiSigasiDeneyi
(const double *d, const double *c,
 const char * const *malzemeler,
 const char *muhendis, const char *sicil,
 int *deneySayisi)
{
    double V;
    double *sonuclar;
    int i, maxIndis, minIndis;

    printf("\n--- DENEY 4: ISI SIGASI HESABI ---\n");

    printf("Hacim (m^3) giriniz: ");

    while (scanf("%lf", &V) != 1) {
        printf("Hatali giris! Tekrar giriniz: ");
        while (getchar() != '\n');
    }

    V = (V < 0) ? -V : V;

    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(d + i)) * V * (*(c + i));
    }

    printf("\n== DENEY TUTANAGI ==\n");
    printf("Muhendis: %s", muhendis);
    printf("Sicil No: %s", sicil);
    printf("Girilen hacim: %.2f m^3\n", V);

    printf("\nMalzeme\t\tIsi Sigasi (J/C)\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-12s\t%.2f\n",
               *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI,
                   &maxIndis, &minIndis);

    printf("\nEn buyuk: %s (%.2f J/C)\n",
           *(malzemeler + maxIndis), *(sonuclar + maxIndis));

    printf("En kucuk: %s (%.2f J/C)\n",
           *(malzemeler + minIndis), *(sonuclar + minIndis));

    printf("===============\n");

    (*deneySayisi)++;

    free(sonuclar);
}

void dogrusalGenlesmeDeneyi
(const double *a,
 const char * const *malzemeler,
 const char *muhendis, const char *sicil,
 int *deneySayisi)
{
    double L0, deltaT, deltaL, sonUzunluk;
    double *sonuclar;
    int i, maxIndis, minIndis;

    printf("\n--- DENEY 5: DOGRUSAL GENLESME ---\n");

    printf("Ilk uzunluk (m): ");
    while (scanf("%lf", &L0) != 1) {
        printf("Hatali giris! Tekrar giriniz: ");
        while (getchar() != '\n');
    }
    L0 = (L0 < 0) ? -L0 : L0;

    printf("Sicaklik degisimi (C): ");
    while (scanf("%lf", &deltaT) != 1) {
        printf("Hatali giris! Tekrar giriniz: ");
        while (getchar() != '\n');
    }
    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    printf("\n== DENEY TUTANAGI ==\n");
    printf("Muhendis: %s", muhendis);
    printf("Sicil No: %s", sicil);
    printf("Ilk uzunluk: %.2f m\n", L0);
    printf("Sicaklik degisimi: %.2f C\n", deltaT);

    printf("\nMalzeme\t\tGenlesme (mm)\tSon uzunluk (m)\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        deltaL = L0 * (*(a + i)) * deltaT;
        sonUzunluk = L0 + deltaL;

        *(sonuclar + i) = deltaL * 1000.0;

        printf("%-12s\t%.2f\t\t%.6f\n",
               *(malzemeler + i),
               *(sonuclar + i),
               sonUzunluk);     }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI,
                   &maxIndis, &minIndis);

    printf("\nEn buyuk genlesme: %s (%.2f mm)\n",
           *(malzemeler + maxIndis),
           *(sonuclar + maxIndis));

    printf("En kucuk genlesme: %s (%.2f mm)\n",
           *(malzemeler + minIndis),
           *(sonuclar + minIndis));

    printf("=========================\n");

    (*deneySayisi)++;

    free(sonuclar);
}

void hacimselGenlesmeDeneyi
(const double *alpha,
 const char * const *malzemeler,
 const char *muhendis, const char *sicil,
 int *deneySayisi)
{
    double V0, deltaT, deltaV, sonHacim;
    double *sonuclar;
    int i, maxIndis, minIndis;

    printf("\n--- DENEY 6: HACIMSEL GENLESME ---\n");

    printf("Ilk hacim (m^3): ");
    while (scanf("%lf", &V0) != 1) {
        printf("Hatali giris! Tekrar giriniz: ");
        while (getchar() != '\n');
    }
    V0 = (V0 < 0) ? -V0 : V0;

    printf("Sicaklik degisimi (C): ");
    while (scanf("%lf", &deltaT) != 1) {
        printf("Hatali giris! Tekrar giriniz: ");
        while (getchar() != '\n');
    }
    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis: %s", muhendis);
    printf("Sicil No: %s", sicil);
    printf("Ilk hacim: %.2f m^3\n", V0);
    printf("Sicaklik degisimi: %.2f C\n", deltaT);

    printf("\nMalzeme\t\tHacim degisimi (cm^3)\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        deltaV = V0 * (3.0 * (*(alpha + i))) * deltaT;

        *(sonuclar + i) = deltaV * 1000000.0;

        sonHacim = V0 + deltaV;

        printf("%-12s\t%.2f\n",
               *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI,
                   &maxIndis, &minIndis);

    printf("\nEn buyuk hacim degisimi: %s (%.2f cm^3)\n",
           *(malzemeler + maxIndis),
           *(sonuclar + maxIndis));

    printf("En kucuk hacim degisimi: %s (%.2f cm^3)\n",
           *(malzemeler + minIndis),
           *(sonuclar + minIndis));

    printf("======================\n");

    (*deneySayisi)++;

    free(sonuclar);
}

void isiIletimDeneyi
(const double *k,
 const char * const *malzemeler,
 const char *muhendis, const char *sicil,
 int *deneySayisi)
{
    double A, da, T1, T2;/*da = kalýnlýk*/
    double *sonuclar;
    int i, maxIndis, minIndis;

    printf("\n--- DENEY 7: ISI ILETIM HIZI ---\n");

    printf("Kesit alani (m^2): ");
    while (scanf("%lf", &A) != 1) {
        printf("Hatali giris! Tekrar giriniz: ");
        while (getchar() != '\n');
    }
    A = (A < 0) ? -A : A;


do {
    printf("Malzeme kalinligi (m): ");

    if (scanf("%lf", &da) != 1) {
        printf("Hatali giris! Sayisal bir deger giriniz.\n");
        while (getchar() != '\n');
        da = 0;
        continue;
    }

    da = (da < 0) ? -da : da;

    if (da == 0) {
        printf("Kalinlik sifir olamaz! Tekrar giriniz.\n");
    }

} while (da == 0);


    printf("Birinci sicaklik (T1): ");
    while (scanf("%lf", &T1) != 1) {
        printf("Hatali giris! Tekrar giriniz: ");
        while (getchar() != '\n');
    }

    printf("Ikinci sicaklik (T2): ");
    while (scanf("%lf", &T2) != 1) {
        printf("Hatali giris! Tekrar giriniz: ");
        while (getchar() != '\n');
    }

    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) =
            (*(k + i)) * A * (T1 - T2) / da;
    }

    printf("\n== DENEY TUTANAGI ==\n");
    printf("Muhendis: %s", muhendis);
    printf("Sicil No: %s", sicil);
    printf("Kesit alani: %.2f m^2\n", A);
    printf("Kalinlik: %.2f m\n", da);
    printf("T1: %.2f C | T2: %.2f C\n", T1, T2);

    printf("\nMalzeme\t\tIsi iletim hizi (W)\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-12s\t%.2f\n",
               *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI,
                   &maxIndis, &minIndis);

    printf("\nEn buyuk: %s (%.2f W)\n",
           *(malzemeler + maxIndis),
           *(sonuclar + maxIndis));

    printf("En kucuk: %s (%.2f W)\n",
           *(malzemeler + minIndis),
           *(sonuclar + minIndis));

    printf("============\n");

    (*deneySayisi)++;

    free(sonuclar);
}

void isinmaSuresiDeneyi
(const double *c,
 const char * const *malzemeler,
 const char *muhendis, const char *sicil,
 int *deneySayisi)

{
    double m, deltaT, P, *sonuclar;
    int i, maxIndis, minIndis;
    int dakika, saniye;

    printf("\n--- DENEY 8: ISINMA SURESI ---\n");

    printf("Kutle (kg): ");
    while (scanf("%lf", &m) != 1) {
        printf("Hatali giris! Tekrar giriniz: ");
        while (getchar() != '\n');
    }
    m = (m < 0) ? -m : m;

    do {
        printf("Sicaklik degisimi (C): ");
        while (scanf("%lf", &deltaT) != 1) {
            printf("Hatali giris! Tekrar giriniz: ");
            while (getchar() != '\n');
        }
        if (deltaT < 0) {
            printf("Sicaklik degisimi negatif olamaz!\n");
        }
    } while (deltaT < 0);

    do {
        printf("Guc (W): ");
        while (scanf("%lf", &P) != 1) {
            printf("Hatali giris! Tekrar giriniz: ");
            while (getchar() != '\n');  }
        P = (P < 0) ? -P : P;

        if (P == 0) {
            printf("Guc sifir olamaz!\n");
        }
    } while (P == 0);

    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) =
            (m * (*(c + i)) * deltaT) / P;
    }

    printf("\n== DENEY TUTANAGI ==\n");
    printf("Muhendis: %s", muhendis);
    printf("Sicil No: %s", sicil);

    printf("\nMalzeme\t\tSure (saniye)\tDakika:Saniye\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
             int dakika, saniye, toplamSaniye;

        toplamSaniye = (int)(*(sonuclar + i) + 0.5);
        dakika = toplamSaniye / 60;
        saniye = toplamSaniye % 60;

        printf("%-12s\t%.2f\t\t%02d:%02d\n",
               *(malzemeler + i),
               *(sonuclar + i), dakika, saniye);
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI,
                   &maxIndis, &minIndis);

    printf("\nEn uzun sure: %s (%.2f saniye)\n",
           *(malzemeler + maxIndis),
           *(sonuclar + maxIndis));

    printf("En kisa sure: %s (%.2f saniye)\n",
           *(malzemeler + minIndis),
           *(sonuclar + minIndis));

    printf("==================\n");

    (*deneySayisi)++;

    free(sonuclar);
}

void isiDengesiDeneyi
(const double *c,
 const char * const *malzemeler,
 const char *muhendis, const char *sicil,
 int *deneySayisi)
{
    double m1, T1, m2, T2;
    double *sonuclar;
    int i, maxIndis, minIndis;

    printf("\n--- DENEY 9: ISI DENGESI ---\n");

    do {
        printf("Malzeme kutlesi (kg): ");
        while (scanf("%lf", &m1) != 1) {
            printf("Hatali giris! Tekrar giriniz: ");
            while (getchar() != '\n');
        }
        m1 = (m1 < 0) ? -m1 : m1;

        printf("Malzeme ilk sicakligi (C): ");
        while (scanf("%lf", &T1) != 1) {
            printf("Hatali giris! Tekrar giriniz: ");
            while (getchar() != '\n');
        }

        printf("Su kutlesi (kg): ");
        while (scanf("%lf", &m2) != 1) {
            printf("Hatali giris! Tekrar giriniz: ");
            while (getchar() != '\n');
        }
        m2 = (m2 < 0) ? -m2 : m2;

        printf("Suyun ilk sicakligi (C): ");
        while (scanf("%lf", &T2) != 1) {
            printf("Hatali giris! Tekrar giriniz: ");
            while (getchar() != '\n');
        }
        if (m1 == 0 && m2 == 0) {
            printf("Iki kutle de sifir olamaz! Tekrar giriniz.\n");
        }
    } while (m1 == 0 && m2 == 0);

    sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) =
            (m1 * (*(c + i)) * T1 +
             m2 * C_SU * T2) /
            (m1 * (*(c + i)) + m2 * C_SU);
    }

    printf("\n== DENEY TUTANAGI ==\n");
    printf("Muhendis: %s", muhendis);
    printf("Sicil No: %s", sicil);

    printf("\nMalzeme\t\tSon sicaklik (C)\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-12s\t%.2f\n",
               *(malzemeler + i), *(sonuclar + i));
    }
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI,
                   &maxIndis, &minIndis);

    printf("\nEn yuksek son sicaklik: %s (%.2f C)\n",
           *(malzemeler + maxIndis),
           *(sonuclar + maxIndis));

    printf("En dusuk son sicaklik: %s (%.2f C)\n",
           *(malzemeler + minIndis),
           *(sonuclar + minIndis));

    if (T1 > T2) {
        printf("\nMalzeme isi verdi, su isi aldi.\n");
    }
    else if (T1 < T2) {
        printf("\nMalzeme isi aldi, su isi verdi.\n");
    }
    else {
        printf("\nIsi alisverisi gerceklesmedi.\n");
    }

    (*deneySayisi)++;

    free(sonuclar);
}

int main(void) {

    char muhendis[100];
    char sicil[30];

    int secim;
    int deneySayisi = 0;

    printf("ISIL DENEY LABORATUVARI\n");
    printf("======================\n");

    printf("Muhendis adi soyadi: ");
    fgets(muhendis, sizeof(muhendis), stdin);

    printf("Laboratuvar sicil numarasi: ");
    fgets(sicil, sizeof(sicil), stdin);

    do {

        printf("\n DENEY MENUSU \n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge Deneyi\n");
        printf("0. Programi Bitir\n");
        printf("\n");

        printf("Deney seciminiz: ");

        if (scanf("%d", &secim) != 1) {

            printf("Hatali giris! Sayisal bir deger giriniz.\n");

            while (getchar() != '\n');

            continue;
        }
        if (secim < 0 || secim > 9) {
            printf("Hatali secim! 0-9 arasinda secim yapiniz.\n");
            continue;
        }
        switch (secim) {

            case 0:
                printf("\nLaboratuvar oturumu sona erdi.\n");
                printf("Yapilan deney sayisi: %d\n", deneySayisi);
                break;


            case 1:
                isiMiktariDeneyi(
                c,
                malzemeler,
                muhendis,
                sicil,
                &deneySayisi    );
        break;

            case 2:
                sicaklikDegisimiDeneyi(
                c,
                malzemeler,
                muhendis,
                sicil,
                &deneySayisi    );
        break;

            case 3:
                kutleOlcumDeneyi(
                d,
                malzemeler,
                muhendis,
                sicil,
                &deneySayisi    );
        break;
            case 4:
                isiSigasiDeneyi(d,c,malzemeler,
                    muhendis, sicil, &deneySayisi   );
        break;
            case 5:
                dogrusalGenlesmeDeneyi(a, malzemeler,
                    muhendis, sicil, &deneySayisi);
        break;
            case 6:
                hacimselGenlesmeDeneyi(a, malzemeler,
                    muhendis, sicil, &deneySayisi);
        break;
            case 7:
                isiIletimDeneyi(k, malzemeler,
                    muhendis, sicil, &deneySayisi);
        break;
            case 8:
                isinmaSuresiDeneyi(c, malzemeler,
                    muhendis, sicil, &deneySayisi);
        break;
            case 9:
                isiDengesiDeneyi(c, malzemeler,
                     muhendis, sicil, &deneySayisi);
    break;


            default:
            printf("\nBu deney henuz eklenmedi.\n");
            break;
}

    } while (secim != 0);

    return 0;
}
