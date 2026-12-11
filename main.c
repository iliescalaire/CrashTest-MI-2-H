#include <stdio.h>
#include <string.h>
#include "lecture.h"
#include "annee.h"
#include "age.h"
#include "accident.h"

int main(int argc, char *argv[])
{
    
    if (argc != 3) {
        quitter_erreur("usage : ./crashTech MODE fichier.csv");
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        lancer_annee(argv[2]);
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        lancer_age(argv[2]);
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        lancer_accident(argv[2]);
    } else {
        quitter_erreur("mode inconnu (YEAR_DATA, AGE_DATA ou CRASH_DATA)");
    }
    return 0;
}