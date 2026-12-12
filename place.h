#ifndef PLACE_H
#define PLACE_H

#include "lecture.h"

/* nombre de personnes tuees, selon leur place dans le vehicule */
typedef struct {
    unsigned int total;         /* nombre total de tues */
    unsigned int conducteur;    /* place 1 */
    unsigned int avant;         /* place 2 : passager avant (copilote) */
    unsigned int pieton;        /* place 10 */
    unsigned int autres;        /* toutes les autres places */
} StatsPlace;

void place_ajouter(StatsPlace *s, Enregistrement *e);
void place_afficher(StatsPlace *s);
void lancer_place(char *chemin);

#endif
