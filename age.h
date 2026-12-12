#ifndef AGE_H
#define AGE_H

#include "lecture.h"


typedef struct MaillonAge {
    unsigned char age;
    unsigned int nb[3][2];      
    struct MaillonAge *suivant;
} MaillonAge;
/* ajoute une personne au maillon de son age  */
void age_ajouter(MaillonAge **tete, Enregistrement *e);
/* Affichage pyramide des ages avec les filtres choisis */
void age_afficher(MaillonAge *tete, int mode, int filtre_type, int filtre_genre);
/* libere la liste chainee */
void age_liberer(MaillonAge *tete);
/* lance le mode AGE_DATA */
void lancer_age(char *chemin);

#endif