#ifndef AGE_H
#define AGE_H

#include "lecture.h"


typedef struct MaillonAge {
    unsigned char age;
    unsigned int nb[3][2];      
    struct MaillonAge *suivant;
} MaillonAge;

void age_ajouter(MaillonAge **tete, Enregistrement *e);
void age_afficher(MaillonAge *tete, int mode, int filtre_type, int filtre_genre);
void age_liberer(MaillonAge *tete);
void lancer_age(char *chemin);

#endif