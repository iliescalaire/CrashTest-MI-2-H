#include <stdio.h>
#include <string.h>
#include "lecture.h"
#include "annee.h"
#include "age.h"

int main(int argc, char *argv[])
{
    /* Il faut exactement 2 arguments : le mode et le fichier */
    if (argc != 3) {
        quitter_erreur("usage : ./crashTech MODE fichier.csv");
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        lancer_annee(argv[2]);
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        lancer_age(argv[2]);
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        quitter_erreur("ce mode n'est pas encore disponible");
    } else {
        quitter_erreur("mode inconnu (YEAR_DATA, AGE_DATA ou CRASH_DATA)");
    }
    return 0;
}
