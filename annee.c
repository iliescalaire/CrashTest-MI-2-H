#include <stdio.h>
#include "annee.h"

#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES 20


typedef struct {
    unsigned int nb_accidents;
    unsigned int indemnes;
    unsigned int tues;
    unsigned int blesses_graves;
    unsigned int blesses_legers;
} StatsAnnee;


StatsAnnee stats[NB_ANNEES];


int derniere_annee = 0;
unsigned int dernier_id = 0;

void annee_ajouter(Enregistrement *e)
{
    int i;

    if (e->annee < ANNEE_MIN || e->annee > ANNEE_MAX) {
        quitter_erreur("annee hors de la plage 2005-2024");
    }
    i = e->annee - ANNEE_MIN;

    if (e->annee != derniere_annee || e->id_collision != dernier_id) {
        stats[i].nb_accidents++;
        derniere_annee = e->annee;
        dernier_id = e->id_collision;
    }

    if (e->gravite == 1) {
        stats[i].indemnes++;
    } else if (e->gravite == 2) {
        stats[i].tues++;
    } else if (e->gravite == 3) {
        stats[i].blesses_graves++;
    } else if (e->gravite == 4) {
        stats[i].blesses_legers++;
    }
}

void annee_afficher(int annee)
{
    int i;

    if (annee < ANNEE_MIN || annee > ANNEE_MAX) {
        printf("Annee invalide : choisissez entre %d et %d.\n",
               ANNEE_MIN, ANNEE_MAX);
        return;
    }
    i = annee - ANNEE_MIN;

    printf("\n===== Statistiques %d =====\n", annee);
    printf("Accidents      : %u\n", stats[i].nb_accidents);
    printf("Indemnes       : %u\n", stats[i].indemnes);
    printf("Tues           : %u\n", stats[i].tues);
    printf("Blesses graves : %u\n", stats[i].blesses_graves);
    printf("Blesses legers : %u\n", stats[i].blesses_legers);
}


void menu_annee(void)
{
    char saisie[32];
    int choix = -1;

    while (choix != 0) {
        printf("\nAnnee a consulter (%d-%d, 0 pour quitter) : ",
               ANNEE_MIN, ANNEE_MAX);
        if (fgets(saisie, 32, stdin) == NULL) {
            choix = 0;
        } else if (sscanf(saisie, "%d", &choix) != 1) {
            printf("Saisie invalide : entrez un nombre.\n");
            choix = -1;
        } else if (choix != 0) {
            annee_afficher(choix);
        }
    }
}


void lancer_annee(char *chemin)
{
    FILE *fichier = ouvrir_fichier(chemin);
    Enregistrement e;

    while (lire_enregistrement(fichier, &e)) {
        annee_ajouter(&e);
    }
    fclose(fichier);
    menu_annee();
}
