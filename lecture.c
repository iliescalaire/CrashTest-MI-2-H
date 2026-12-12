#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lecture.h"
/* affiche un message d'erreur puis arrete le programme */
void quitter_erreur(char *message)
{
    printf("Erreur : %s\n", message);
    exit(1);
}

/* ouvre le fichier csv */
FILE *ouvrir_fichier(char *chemin)
{
    char ligne[256];
    FILE *fichier = fopen(chemin, "r");

    if (fichier == NULL) {
        quitter_erreur("impossible d'ouvrir le fichier");
    }
    if (fgets(ligne, 256, fichier) == NULL) {
        quitter_erreur("le fichier est vide");
    }
    return fichier;
}
/* lit une ligne et l'a range dans la structure e */
int lire_enregistrement(FILE *fichier, Enregistrement *e)
{
    int annee, collision, place, usager, gravite, genre, naissance, trajet;
    char vehicule[4];
    int nb_valeurs;

    nb_valeurs = fscanf(fichier, "%d;%d;%3[^;];%d;%d;%d;%d;%d;%d",
                        &annee, &collision, vehicule, &place, &usager,
                        &gravite, &genre, &naissance, &trajet);

    if (nb_valeurs == EOF) {
        return 0;
    }
    if (nb_valeurs != 9) {
        quitter_erreur("ligne du fichier mal formee");
    }
    e->annee = annee;
    e->id_collision = collision;
    strcpy(e->id_vehicule, vehicule);
    e->place = place;
    e->type_usager = usager;
    e->gravite = gravite;
    e->genre = genre;
    e->annee_naissance = naissance;
    e->trajet = trajet;
    return 1;
}