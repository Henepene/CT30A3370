// LUT CT30A3370, projekti 2: https://moodle.lut.fi/mod/page/view.php?id=2132241
// Tausta: https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/initial-utilities
// Toteutuksessa ja testauksessa käytetty OpenAI Codexia.
#include <stdio.h>

int main(int argc, char *argv[])
{
    unsigned char puskuri[8192];

    for (int i = 1; i < argc; i++) {
        FILE *syote = fopen(argv[i], "rb");
        if (syote == NULL) {
            puts("my-cat: cannot open file");
            return 1;
        }

        // Kopioidaan myös nollatavut eikä lisätä rivinvaihtoja.
        size_t maara;
        while ((maara = fread(puskuri, 1, sizeof puskuri, syote)) > 0) {
            if (fwrite(puskuri, 1, maara, stdout) != maara) {
                fclose(syote);
                return 1;
            }
        }
        int virhe = ferror(syote);
        if (fclose(syote) != 0 || virhe) {
            return 1;
        }
    }
    return fflush(stdout) != 0;
}
