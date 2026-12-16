#include <stdio.h>

/* ------------------------------------------------------------------ */
/* 1. Velikosti datovych typu                                         */
/* ------------------------------------------------------------------ */

/* Pomoci return lze vratit jen jednu hodnotu, ale my chceme ctyri.
   Proto funkce dostane ADRESY promennych z mainu a vysledky do nich
   zapise pres ukazatele (*promenna = ...). */
void zjisti_velikosti(int *velikost_int, int *velikost_char,
                      int *velikost_double, int *velikost_float) {
    *velikost_int = (int) sizeof(int);
    *velikost_char = (int) sizeof(char);
    *velikost_double = (int) sizeof(double);
    *velikost_float = (int) sizeof(float);
}

/* ------------------------------------------------------------------ */
/* 2. Prohozeni prvnich 4 bajtu s druhymi 4 bajty cisla typu double   */
/* ------------------------------------------------------------------ */

/* Funkce dostane adresu cisla. Pretypovanim na unsigned char * se na
   stejnou pamet podivame jako na pole jednotlivych bajtu.
   Predpoklad: double ma 8 bajtu (na beznych pocitacich plati). */
void prohod_pulky(double *cislo) {
    unsigned char *bajty = (unsigned char *) cislo;
    int pulka = (int) sizeof(double) / 2; /* = 4 */

    for (int i = 0; i < pulka; i++) {
        unsigned char pomocna = bajty[i];
        bajty[i] = bajty[i + pulka];
        bajty[i + pulka] = pomocna;
    }
}

/* ------------------------------------------------------------------ */
/* 3. Vypis cisla typu double po jednotlivych bajtech                 */
/* ------------------------------------------------------------------ */

/* Vrati bajt cislo 'index' (0 az 7) z pameti cisla. Je oddelena od
   vypisu, aby sla snadno otestovat. */
unsigned char ziskej_bajt(double cislo, int index) {
    unsigned char *bajty = (unsigned char *) &cislo;
    return bajty[index];
}

/* Vypise bajty v poradi, v jakem jsou ulozene v pameti (hexadecimalne). */
void vypis_bajty(double cislo) {
    for (int i = 0; i < (int) sizeof(double); i++) {
        printf("%02X ", ziskej_bajt(cislo, i));
    }
    printf("\n");
}

/* ------------------------------------------------------------------ */
/* 4. Testy                                                           */
/* ------------------------------------------------------------------ */

/* Vypise vysledek jedne kontroly. Vraci 0 (v poradku) nebo 1 (chyba),
   takze se chyby daji scitat. */
int kontrola(const char *popis, int podminka) {
    if (podminka) {
        printf("  [OK]    %s\n", popis);
        return 0;
    }
    printf("  [CHYBA] %s\n", popis);
    return 1;
}

int test_velikosti(void) {
    int chyby = 0;
    int i, c, d, f;

    printf("test_velikosti:\n");
    zjisti_velikosti(&i, &c, &d, &f);

    chyby += kontrola("char ma 1 bajt (garantuje norma jazyka C)", c == 1);
    chyby += kontrola("int ma 4 bajty (typicky)", i == 4);
    chyby += kontrola("float ma 4 bajty (typicky)", f == 4);
    chyby += kontrola("double ma 8 bajtu (typicky)", d == 8);
    return chyby;
}

int test_prohozeni(void) {
    int chyby = 0;
    int n = (int) sizeof(double);
    int pulka = n / 2;
    int vse_sedi = 1;
    double x = 1.5;
    double nula = 0.0;
    unsigned char puvodni[sizeof(double)];

    printf("test_prohozeni:\n");

    /* Zapamatujeme si bajty pred prohozenim. */
    for (int i = 0; i < n; i++) {
        puvodni[i] = ziskej_bajt(x, i);
    }

    prohod_pulky(&x);

    /* Prvni pulka musi byt puvodni druha a naopak. */
    for (int i = 0; i < pulka; i++) {
        if (ziskej_bajt(x, i) != puvodni[i + pulka]) {
            vse_sedi = 0;
        }
        if (ziskej_bajt(x, i + pulka) != puvodni[i]) {
            vse_sedi = 0;
        }
    }
    chyby += kontrola("prvni 4 bajty jsou puvodni druhe 4 a naopak", vse_sedi);

    prohod_pulky(&x);
    chyby += kontrola("dvojite prohozeni vrati puvodni hodnotu", x == 1.5);

    prohod_pulky(&nula);
    chyby += kontrola("nula zustane po prohozeni nulou", nula == 0.0);
    return chyby;
}

/* Predpoklad: little-endian (x86, ARM), nejnizsi bajt je v pameti prvni.
   Cislo 1.0 ma v pameti bajty: 00 00 00 00 00 00 F0 3F */
int test_bajty(void) {
    int chyby = 0;
    int nuly_jednicka = 1;
    int nuly_nula = 1;

    printf("test_bajty:\n");

    for (int i = 0; i < 6; i++) {
        if (ziskej_bajt(1.0, i) != 0x00) {
            nuly_jednicka = 0;
        }
    }
    for (int i = 0; i < (int) sizeof(double); i++) {
        if (ziskej_bajt(0.0, i) != 0x00) {
            nuly_nula = 0;
        }
    }

    chyby += kontrola("1.0: bajty 0 az 5 jsou nulove", nuly_jednicka);
    chyby += kontrola("1.0: bajt 6 je 0xF0", ziskej_bajt(1.0, 6) == 0xF0);
    chyby += kontrola("1.0: bajt 7 je 0x3F", ziskej_bajt(1.0, 7) == 0x3F);
    chyby += kontrola("0.0: vsechny bajty jsou nulove", nuly_nula);
    return chyby;
}

/* ------------------------------------------------------------------ */
/* main                                                               */
/* ------------------------------------------------------------------ */

int main(void) {
    int velikost_int, velikost_char, velikost_double, velikost_float;
    double cislo = 1.5;
    int chyby;

    /* 1. Funkce zapise vysledky do nasich promennych, vypis je az tady. */
    zjisti_velikosti(&velikost_int, &velikost_char, &velikost_double, &velikost_float);
    printf("Velikost int:    %d bajtu\n", velikost_int);
    printf("Velikost char:   %d bajtu\n", velikost_char);
    printf("Velikost double: %d bajtu\n", velikost_double);
    printf("Velikost float:  %d bajtu\n", velikost_float);

    /* 2. a 3. Vypis bajtu pred a po prohozeni pulek. */
    printf("\nBajty cisla %.1f pred prohozenim: ", cislo);
    vypis_bajty(cislo);

    prohod_pulky(&cislo);
    printf("Bajty po prohozeni pulek:         ");
    vypis_bajty(cislo);

    /* 4. Testy */
    printf("\n=== TESTY ===\n");
    chyby = test_velikosti() + test_prohozeni() + test_bajty();

    if (chyby == 0) {
        printf("\nVsechny testy prosly.\n");
    } else {
        printf("\nPocet chyb: %d\n", chyby);
    }
    return chyby == 0 ? 0 : 1;
}