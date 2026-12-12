#ifndef ACCIDENT_H
#define ACCIDENT_H

#include "lecture.h"

/* une victime d'un vehicule (liste chainee) */
typedef struct Victime {
    unsigned char age;          /* 255 = age inconnu */
    unsigned char type_usager;
    unsigned char genre;
    unsigned char gravite;
    struct Victime *suivant;
} Victime;

/* un vehicule d'un accident avec ses victimes */
typedef struct Vehicule {
    char id_vehicule[4];
    signed char trajet;
    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;

/* Un noeud de l'AVL = un accident avec ses vehicules */
typedef struct NoeudAccident {
    unsigned long long cle;     /* annee * 100000000 + id_collision */
    char hauteur;
    Vehicule *vehicules;
    struct NoeudAccident *gauche;
    struct NoeudAccident *droit;
} NoeudAccident;

/* calcule la cle d'un accident a partir de l'annee et de l'id */
unsigned long long creer_cle(int annee, int id_collision);
/* ajoute une victime dans l'AVL  */
NoeudAccident *accident_inserer(NoeudAccident *racine, Enregistrement *e);
/* Cherche un accident par sa cle  */
NoeudAccident *accident_chercher(NoeudAccident *racine, unsigned long long cle);
/* affichage accident avec vehicules et victimes */
void accident_afficher(NoeudAccident *noeud);
/* libere l'arbre */
void accident_liberer(NoeudAccident *racine);
/* lance le mode CRASH_DATA */
void lancer_accident(char *chemin);

#endif

