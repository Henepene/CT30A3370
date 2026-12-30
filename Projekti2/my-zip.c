// LUT CT30A3370, projekti 2: https://moodle.lut.fi/mod/page/view.php?id=2132241
// Tausta: https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/initial-utilities
// Toteutuksessa ja testauksessa käytetty OpenAI Codexia.
#include <stdint.h>
#include <stdio.h>

static int kirjoitaSarja(int32_t maara, int tavu)
{
    // Erilliset kirjoitukset tuottavat tasan viisi tavua ilman täytetavuja.
    return fwrite(&maara, sizeof maara, 1, stdout) != 1 ||
           putchar(tavu) == EOF;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        puts("my-zip: file1 [file2 ...]");
        return 1;
    }

    // Sama sarja voi jatkua seuraavan tiedoston alussa.
    int edellinen = EOF;
    int32_t maara = 0;
    for (int i = 1; i < argc; i++) {
        FILE *syote = fopen(argv[i], "rb");
        if (syote == NULL) {
            fprintf(stderr, "my-zip: cannot open file\n");
            return 1;
        }
        int tavu;
        while ((tavu = fgetc(syote)) != EOF) {
            if (tavu != edellinen || maara == INT32_MAX) {
                if (maara > 0 && kirjoitaSarja(maara, edellinen)) {
                    fclose(syote);
                    return 1;
                }
                edellinen = tavu;
                maara = 0;
            }
            maara++;
        }
        int virhe = ferror(syote);
        if (fclose(syote) != 0 || virhe) {
            return 1;
        }
    }
    if (maara > 0 && kirjoitaSarja(maara, edellinen)) {
        return 1;
    }
    return fflush(stdout) != 0;
}
