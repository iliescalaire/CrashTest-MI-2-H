#ifndef ANNEE_H
#define ANNEE_H

#include "lecture.h"
/* ajoute une victime aux statistiques de son annee */
void annee_ajouter(Enregistrement *e);
/* affiche les statistiques d'une annee */
void annee_afficher(int annee);
/* lance le mode YEAR_DATA */
void lancer_annee(char *chemin);

#endif
