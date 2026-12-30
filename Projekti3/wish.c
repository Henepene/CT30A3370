// LUT CT30A3370, projekti 3: https://moodle.lut.fi/mod/page/view.php?id=2132242
// Tausta: https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/processes-shell
// Toteutuksessa ja testauksessa on käytetty OpenAI Codexia.
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static const char erotin[] = " \t\r\n\v\f";
static char **polut;

static void virhe(const char *viesti)
{
    if (getenv("WISH_STANDARD_ERRORS") != NULL)
        viesti = "An error has occurred\n";
    fprintf(stderr, "%s", viesti);
}

static void vapautaPolut(char **lista)
{
    if (lista == NULL)
        return;
    for (size_t i = 0; lista[i]; i++)
        free(lista[i]);
    free(lista);
}

// Rivipuskuri käytetään uudelleen. Säilytetään hakemistot omina kopioinaan
// ja korvataan vanha lista vasta, kun uusi on kokonaan valmis.
static int vaihdaPolut(char **uudet, size_t n)
{
    char **lista = calloc(n + 1, sizeof *lista);
    if (!lista)
        return -1;
    for (size_t i = 0; i < n; i++) {
        lista[i] = strdup(uudet[i]);
        if (!lista[i]) {
            vapautaPolut(lista);
            return -1;
        }
    }
    vapautaPolut(polut);
    polut = lista;
    return 0;
}

// Vain lapsiprosessi muuttaa tiedostokuvaajiaan. Molemmat tulosteet
// jakavat saman kirjoituskohdan, joten ne eivät korvaa toisiaan.
static int ohjaa(const char *nimi)
{
    int fd = open(nimi, O_CREAT | O_WRONLY | O_TRUNC, 0666);
    if (fd < 0)
        return -1;
    int ok = dup2(fd, STDOUT_FILENO) >= 0 && dup2(fd, STDERR_FILENO) >= 0;
    if (fd > STDERR_FILENO && close(fd) < 0)
        return -1;
    return ok ? 0 : -1;
}

static void suorita(char **args, const char *kohde)
{
    for (size_t i = 0; polut[i]; i++) {
        size_t koko = strlen(polut[i]) + strlen(args[0]) + 2;
        char *nimi = malloc(koko);
        if (!nimi) {
            virhe("Out of memory\n");
            return;
        }
        snprintf(nimi, koko, "%s/%s", polut[i], args[0]);
        if (access(nimi, X_OK) == 0) {
            if (kohde && ohjaa(kohde) < 0) {
                virhe("Cannot open output file\n");
                free(nimi);
                return;
            }
            execv(nimi, args);
            // Onnistunut execv korvaa koko prosessin eikä palaa.
            virhe("Cannot execute command\n");
            free(nimi);
            return;
        }
        free(nimi);
    }
    virhe("Command not found\n");
}

// Palautetaan 1, jos käynnistettiin lapsi, 0 muulloin ja -1 exitille.
static int komento(char *osa, char **args)
{
    char *kohde = strchr(osa, '>');
    if (kohde) {
        *kohde++ = '\0';
        kohde += strspn(kohde, erotin);
        size_t pituus = strcspn(kohde, erotin);
        if (!pituus || strchr(kohde, '>') ||
            kohde[pituus + strspn(kohde + pituus, erotin)] != '\0') {
            virhe("Invalid redirection\n");
            return 0;
        }
        kohde[pituus] = '\0';
    }

    size_t n = 0;
    char *tila;
    for (char *s = strtok_r(osa, erotin, &tila); s; s = strtok_r(NULL, erotin, &tila))
        args[n++] = s;
    args[n] = NULL;
    if (n == 0) {
        if (kohde)
            virhe("Missing command\n");
        return 0;
    }

    // Sisäisten komentojen muutosten pitää säilyä seuraavilla riveillä.
    if (strcmp(args[0], "exit") == 0) {
        if (n == 1)
            return -1;
        virhe("exit: expected no arguments\n");
    } else if (strcmp(args[0], "cd") == 0) {
        if (n != 2)
            virhe("cd: expected one argument\n");
        else if (chdir(args[1]) < 0)
            virhe("cd: cannot change directory\n");
    } else if (strcmp(args[0], "path") == 0) {
        if (vaihdaPolut(args + 1, n - 1) < 0)
            virhe("Out of memory\n");
    } else {
        pid_t pid = fork();
        if (pid < 0)
            virhe("Cannot create process\n");
        else if (pid == 0) {
            suorita(args, kohde);
            _exit(1);
        } else
            return 1;
    }
    return 0;
}

static int kasitteleRivi(char *rivi)
{
    // Jokaisen kahden sanan välissä on ainakin yksi erotin.
    char **args = calloc(strlen(rivi) / 2 + 2, sizeof *args);
    if (!args) {
        virhe("Out of memory\n");
        return 0;
    }
    size_t lapsia = 0;
    int lopeta = 0;
    char *tila;
    for (char *osa = strtok_r(rivi, "&", &tila); osa; osa = strtok_r(NULL, "&", &tila)) {
        int tulos = komento(osa, args);
        if (tulos < 0) {
            lopeta = 1;
            break;
        }
        lapsia += tulos;
    }
    free(args);

    // Odotus alkaa vasta, kun kaikki rivin komennot on käynnistetty.
    while (lapsia > 0) {
        if (wait(NULL) >= 0)
            lapsia--;
        else if (errno != EINTR) {
            virhe("Cannot wait for process\n");
            break;
        }
    }
    return lopeta;
}

int main(int argc, char **argv)
{
    if (argc > 2) {
        virhe("Usage: wish [batch_file]\n");
        return 1;
    }
    FILE *syote = argc == 2 ? fopen(argv[1], "r") : stdin;
    if (!syote) {
        virhe("Cannot open batch file\n");
        return 1;
    }

    char *rivi = NULL;
    size_t koko = 0;
    int tila = 0;
    char *alku[] = {"/bin"};
    if (vaihdaPolut(alku, 1) < 0) {
        virhe("Out of memory\n");
        tila = 1;
    }
    while (!tila) {
        if (syote == stdin && (printf("wish> ") < 0 || fflush(stdout) != 0)) {
            virhe("Cannot print prompt\n");
            tila = 1;
            break;
        }
        if (getline(&rivi, &koko, syote) < 0) {
            if (!feof(syote)) {
                virhe("Cannot read input\n");
                tila = 1;
            }
            break;
        }
        if (kasitteleRivi(rivi))
            break;
    }
    free(rivi);
    vapautaPolut(polut);
    if (syote != stdin && fclose(syote) != 0) {
        virhe("Cannot close batch file\n");
        tila = 1;
    }
    return tila;
}
