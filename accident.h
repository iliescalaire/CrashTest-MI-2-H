#ifndef ACCIDENT_H
#define ACCIDENT_H

#include "lecture.h"

/* Une victime d'un vehicule (liste chainee) */
typedef struct Victime {
    unsigned char age;          /* 255 = age inconnu */
    unsigned char type_usager;
    unsigned char genre;
    unsigned char gravite;
    struct Victime *suivant;
} Victime;

/* Un vehicule d'un accident (liste chainee), avec ses victimes */
typedef struct Vehicule {
    char id_vehicule[4];
    signed char trajet;
    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;

/* Un noeud de l'AVL = un accident, avec ses vehicules */
typedef struct NoeudAccident {
    unsigned long long cle;     /* annee * 100000000 + id_collision */
    char hauteur;
    Vehicule *vehicules;
    struct NoeudAccident *gauche;
    struct NoeudAccident *droit;
} NoeudAccident;

unsigned long long creer_cle(int annee, int id_collision);
NoeudAccident *accident_inserer(NoeudAccident *racine, Enregistrement *e);
NoeudAccident *accident_chercher(NoeudAccident *racine, unsigned long long cle);
void accident_afficher(NoeudAccident *noeud);
void accident_liberer(NoeudAccident *racine);
void lancer_accident(char *chemin);

#endif

