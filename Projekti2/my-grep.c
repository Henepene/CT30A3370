// LUT CT30A3370, projekti 2: https://moodle.lut.fi/mod/page/view.php?id=2132241
// Tausta: https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/initial-utilities
// Toteutuksessa ja testauksessa käytetty OpenAI Codexia.
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int etsi(FILE *syote, const char *haku)
{
    char *rivi = NULL;
    size_t koko = 0;
    ssize_t pituus;

    // getline kasvattaa puskuria tarpeen mukaan ja säilyttää rivinvaihdon.
    while ((pituus = getline(&rivi, &koko, syote)) != -1) {
        if (strstr(rivi, haku) != NULL) {
            if (fwrite(rivi, 1, pituus, stdout) != (size_t)pituus) {
                free(rivi);
                return 1;
            }
        }
    }
    free(rivi);
    return ferror(syote) || !feof(syote);
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        puts("my-grep: searchterm [file ...]");
        return 1;
    }
    if (argc == 2) {
        return etsi(stdin, argv[1]) || fflush(stdout) != 0;
    }

    for (int i = 2; i < argc; i++) {
        FILE *syote = fopen(argv[i], "r");
        if (syote == NULL) {
            puts("my-grep: cannot open file");
            return 1;
        }
        int virhe = etsi(syote, argv[1]);
        if (fclose(syote) != 0 || virhe) {
            return 1;
        }
    }
    return fflush(stdout) != 0;
}
