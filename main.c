#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define VSTUP  "beh.txt"
#define VYSTUP "vysledkova_listina.txt"
#define POCET 22
#define MAX 200
#define ODDELOVACE ";\n"

typedef struct {
    int den;
    int mesic;
    int rok;
} DATUM;

typedef struct {
    int hodiny;
    int minuty;
    int sekundy;
} CAS;

typedef struct {
    int startovniCislo;
    char prijmeni[30];
    char jmeno[30];
    DATUM narozeni;
    char stat[4];
    char oddil[80];
    CAS cas;
} ZAVODNIK;

DATUM vratDatum(const char *retezec) {
    DATUM datum;
    sscanf(retezec, "%d.%d.%d", &datum.den, &datum.mesic, &datum.rok);
    return datum;
}

CAS vratCas(const char *retezec) {
    CAS cas;
    sscanf(retezec, "%d:%d:%d", &cas.hodiny, &cas.minuty, &cas.sekundy);
    return cas;
}

int nactiData(ZAVODNIK *zavodnici) {
    FILE *fr;
    char blok[MAX];
    char *udaj;
    int i = 0;
    int pocet;

    fr = fopen(VSTUP, "r");
    if (fr == NULL) {
        printf("Chyba pri otevirani souboru %s.\n", VSTUP);
        exit(EXIT_FAILURE);
    } else {
        while (fgets(blok, MAX, fr) != NULL) {
            if (i > 0) {
                pocet = 0;
                udaj = strtok(blok, ODDELOVACE);
                while (udaj != NULL) {
                    switch (pocet) {
                        case 0:
                            zavodnici[i - 1].startovniCislo = strtol(udaj, NULL, 10);
                            break;
                        case 1:
                            strcpy(zavodnici[i - 1].prijmeni, udaj);
                            break;
                        case 2:
                            strcpy(zavodnici[i - 1].jmeno, udaj);
                            break;
                        case 3:
                            zavodnici[i - 1].narozeni = vratDatum(udaj);
                            break;
                        case 4:
                            strcpy(zavodnici[i - 1].stat, udaj);
                            break;
                        case 5:
                            strcpy(zavodnici[i - 1].oddil, udaj);
                            break;
                        case 6:
                            zavodnici[i - 1].cas = vratCas(udaj);
                            break;
                        default:
                            break;
                    }
                    udaj = strtok(NULL, ODDELOVACE);
                    pocet++;
                }
            }
            i++;
        }
        if (fclose(fr) == EOF) {
            printf("Chyba pri zavirani souboru %s.\n", VSTUP);
        }
    }
    return i - 1;
}

int vratVek(DATUM datum) {
    time_t t = time(NULL);
    struct tm *ted = localtime(&t);
    int vek = (ted->tm_year + 1900) - datum.rok;
    if (datum.mesic > (ted->tm_mon + 1) ||
        (datum.mesic == (ted->tm_mon + 1) && datum.den > ted->tm_mday)) {
        vek--;
    }
    return vek;
}

ZAVODNIK nejstarsiZavodnik(ZAVODNIK *zavodnici, int pocet) {
    ZAVODNIK nejstarsi = zavodnici[0];
    int maxVek = vratVek(zavodnici[0].narozeni);

    for (int i = 1; i < pocet; ++i) {
        int vek = vratVek(zavodnici[i].narozeni);
        if (vek > maxVek) {
            maxVek = vek;
            nejstarsi = zavodnici[i];
        }
    }
    return nejstarsi;
}

void vypisDoKonzole(ZAVODNIK *zavodnici, int pocet) {
    int pocetCechu = 0;
    ZAVODNIK nejstarsi = nejstarsiZavodnik(zavodnici, pocet);

    printf("S T A R T O V N I  L I S T I N A  -  M A R A T O N\n");
    printf("--------------------------------------------------\n");
    printf("cislo|  prijmeni  |   jmeno    |  narozen  |stat|               klub             |   cas   |\n");
    printf("--------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < pocet; i++) {
        printf("%5d|  %10s| %11s| %02d.%02d.%4d| %3s|  %30s|  %d:%02d:%02d|\n",
               zavodnici[i].startovniCislo,
               zavodnici[i].prijmeni,
               zavodnici[i].jmeno,
               zavodnici[i].narozeni.den,
               zavodnici[i].narozeni.mesic,
               zavodnici[i].narozeni.rok,
               zavodnici[i].stat,
               zavodnici[i].oddil,
               zavodnici[i].cas.hodiny,
               zavodnici[i].cas.minuty,
               zavodnici[i].cas.sekundy);
        if (strcmp(zavodnici[i].stat, "CZE") == 0) {
            pocetCechu++;
        }
    }
    printf("--------------------------------------------------------------------------------------------\n");
    printf("\nCelkovy pocet zavodniku je %d.\n", pocet);
    printf("Cechu je %d.\n", pocetCechu);
    printf("Nejstarsim zavodnikem je %s %s narozen v roce %d. Je mu %d let.\n", nejstarsi.prijmeni, nejstarsi.jmeno,
           nejstarsi.narozeni.rok,
           vratVek(nejstarsi.narozeni));
}

CAS sekundyNaCas(int sek) {
    CAS cas;
    if (sek < 0) sek = 0;
    cas.hodiny = sek / 3600;
    sek %= 3600;
    cas.minuty = sek / 60;
    cas.sekundy = sek % 60;
    return cas;
}

int casNaSekundy(CAS cas) {
    return cas.hodiny * 3600 + cas.minuty * 60 + cas.sekundy;
}

void vymen(ZAVODNIK *a, ZAVODNIK *b) {
    ZAVODNIK t = *a;
    *a = *b;
    *b = t;
}

void serad(ZAVODNIK *zavodnici, int pocet) {
    int i, j, serazen;
    for (i = 0; i < pocet - 1; i++) {
        serazen = 0;
        for (j = 0; j < pocet - i - 1; j++) {
            if (casNaSekundy(zavodnici[j].cas) > casNaSekundy(zavodnici[j + 1].cas)) {
                vymen(&zavodnici[j], &zavodnici[j + 1]);
                serazen = 1;
            }
        }
        if (!serazen) break;
    }
}

void zapisDoSouboru(ZAVODNIK *zavodnici, int pocet) {
    FILE *fw = fopen(VYSTUP, "w");
    serad(zavodnici, pocet);
    if (fw == NULL) {
        printf("Chyba pri otevirani souboru %s.\n", VYSTUP);
        exit(EXIT_FAILURE);
    }

    fprintf(fw, "V Y S L E D K O V A  L I S T I N A  -  M A R A T O N\n");
    fprintf(fw,
            "-----------------------------------------------------------------------------------------------------------\n");
    fprintf(fw,
            "poradi|cislo|  prijmeni  |   jmeno    |  narozen  |stat|             klub              |   cas   | ztrata |\n");
    fprintf(fw,
            "-----------------------------------------------------------------------------------------------------------\n");

    int casPrvniho = casNaSekundy(zavodnici[0].cas);
    for (int i = 0; i < pocet; i++) {
        int casAktualni = casNaSekundy(zavodnici[i].cas);
        CAS ztrata = sekundyNaCas(casAktualni - casPrvniho);
        fprintf(fw, "  %3d.| %4d| %11s| %11s| %02d.%02d.%4d| %3s| %30s|  %d:%02d:%02d|+%d:%02d:%02d|\n",
                i + 1,
                zavodnici[i].startovniCislo,
                zavodnici[i].prijmeni,
                zavodnici[i].jmeno,
                zavodnici[i].narozeni.den,
                zavodnici[i].narozeni.mesic,
                zavodnici[i].narozeni.rok,
                zavodnici[i].stat,
                zavodnici[i].oddil,
                zavodnici[i].cas.hodiny,
                zavodnici[i].cas.minuty,
                zavodnici[i].cas.sekundy,
                ztrata.hodiny,
                ztrata.minuty,
                ztrata.sekundy);
    }
    fprintf(fw,
            "-----------------------------------------------------------------------------------------------------------\n");

    if (fclose(fw) == EOF) {
        printf("Chyba pri uzavirani souboru %s.\n", VYSTUP);
        exit(EXIT_FAILURE);
    }
}

int main(void) {
    ZAVODNIK zavodnici[POCET];
    int pocet;

    pocet = nactiData(zavodnici);
    if (pocet != POCET) {
        printf("Nebyli nacteni vsichni zavodnici.\n");
        exit(EXIT_FAILURE);
    }

    vypisDoKonzole(zavodnici, pocet);
    zapisDoSouboru(zavodnici, pocet);
    return 0;
}