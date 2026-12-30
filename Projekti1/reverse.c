#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/stat.h>

typedef struct Rivi {
    char *teksti;
    struct Rivi *seuraava;
} Rivi;

// Esimerkiksi "input.txt" ja "./input.txt" voivat olla sama tiedosto.
int samaTiedosto(const char *syote, const char *tulos)
{
    struct stat alkuperainen, kohde;

    if (stat(syote, &alkuperainen) != 0 || stat(tulos, &kohde) != 0) {
        return 0;
    }

    // Verrataan levyn ja tiedoston tunnuksia.
    return alkuperainen.st_dev == kohde.st_dev &&
           alkuperainen.st_ino == kohde.st_ino;
}

void vapautaLista(Rivi *alku)
{
    while (alku != NULL) {
        Rivi *seuraava = alku->seuraava;
        free(alku->teksti);
        free(alku);
        alku = seuraava;
    }
}

int main(int argc, char *argv[])
{
    FILE *syote = stdin;
    FILE *tulos = stdout;
    Rivi *alku = NULL;
    char *teksti = NULL;
    size_t koko = 0;
    ssize_t pituus;
    int paluuarvo = 0;

    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        return 1;
    }

    if (argc >= 2) {
        syote = fopen(argv[1], "r");
        if (syote == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            return 1;
        }
    }

    if (argc == 3) {
        // Tarkistus ennen avaamista, koska "w" tyhjentää tiedoston.
        if (samaTiedosto(argv[1], argv[2])) {
            fprintf(stderr, "Input and output file must differ\n");
            fclose(syote);
            return 1;
        }

        tulos = fopen(argv[2], "w");
        if (tulos == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            fclose(syote);
            return 1;
        }
    }

    while ((pituus = getline(&teksti, &koko, syote)) != -1) {
        // Tulostus lisää jokaisen rivin loppuun yhden rivinvaihdon.
        if (teksti[pituus - 1] == '\n') {
            teksti[pituus - 1] = '\0';
        }

        Rivi *uusi = malloc(sizeof(Rivi));
        if (uusi == NULL) {
            fprintf(stderr, "malloc failed\n");
            paluuarvo = 1;
            break;
        }

        // Uusin rivi tulee aina listan alkuun, joten järjestys kääntyy.
        uusi->teksti = teksti;
        uusi->seuraava = alku;
        alku = uusi;

        // Edellinen teksti kuuluu nyt listalle. getline varaa uuden tilan.
        teksti = NULL;
        koko = 0;
    }

    if (paluuarvo == 0 && !feof(syote)) {
        if (errno == ENOMEM) {
            fprintf(stderr, "malloc failed\n");
        } else {
            fprintf(stderr, "error: cannot read input\n");
        }
        paluuarvo = 1;
    }
    free(teksti);
    if (syote != stdin) {
        fclose(syote);
    }

    if (paluuarvo == 0) {
        for (Rivi *rivi = alku; rivi != NULL; rivi = rivi->seuraava) {
            if (fprintf(tulos, "%s\n", rivi->teksti) < 0) {
                paluuarvo = 1;
                break;
            }
        }
        if (fflush(tulos) != 0) {
            paluuarvo = 1;
        }
        if (paluuarvo != 0) {
            fprintf(stderr, "error: cannot write output\n");
        }
    }

    if (tulos != stdout) {
        fclose(tulos);
    }
    vapautaLista(alku);
    return paluuarvo;
}
