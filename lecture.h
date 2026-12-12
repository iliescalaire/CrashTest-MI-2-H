#ifndef LECTURE_H
#define LECTURE_H

#include <stdio.h>

/* Une ligne du CSV = une victime d'un accident */
typedef struct {
    unsigned short annee;
    unsigned int id_collision;
    char id_vehicule[4];
    unsigned char place;
    unsigned char type_usager;
    unsigned char gravite;
    unsigned char genre;
    unsigned short annee_naissance;
    signed char trajet;
} Enregistrement;

FILE *ouvrir_fichier(char *chemin);
int lire_enregistrement(FILE *fichier, Enregistrement *e);
void quitter_erreur(char *message);

#endif

