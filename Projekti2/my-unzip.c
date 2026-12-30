// LUT CT30A3370, projekti 2: https://moodle.lut.fi/mod/page/view.php?id=2132241
// Tausta: https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/initial-utilities
// Toteutuksessa ja testauksessa käytetty OpenAI Codexia.
#include <stdint.h>
#include <stdio.h>

static int pura(FILE *syote)
{
    int32_t maara;
    size_t luettu;

    // Luetaan pituus tavuina, jotta myös katkennut luku havaitaan.
    while ((luettu = fread(&maara, 1, sizeof maara, syote)) > 0) {
        int tavu = fgetc(syote);
        if (luettu != sizeof maara || tavu == EOF || maara <= 0) {
            fprintf(stderr, "my-unzip: invalid input\n");
            return 1;
        }
        for (int32_t i = 0; i < maara; i++) {
            if (putchar(tavu) == EOF) {
                return 1;
            }
        }
    }
    return ferror(syote) != 0;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        puts("my-unzip: file1 [file2 ...]");
        return 1;
    }
    for (int i = 1; i < argc; i++) {
        FILE *syote = fopen(argv[i], "rb");
        if (syote == NULL) {
            fprintf(stderr, "my-unzip: cannot open file\n");
            return 1;
        }
        int virhe = pura(syote);
        if (fclose(syote) != 0 || virhe) {
            return 1;
        }
    }
    return fflush(stdout) != 0;
}
