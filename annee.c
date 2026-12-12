
#include <stdio.h>
#include "annee.h"
 
#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES 20
#define NB_CRITERES 5
/* Codes de couleur du terminal */
#define RESET "\033[0m"
#define GRAS  "\033[1m"
#define VERT  "\033[32m"
#define ROUGE "\033[31m"
 
 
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
 
/* ---------- Bonus : meilleure et pire annee ---------- */
 
/* Valeur de l'annee s pour un critere (0 a NB_CRITERES - 1) */
unsigned int valeur_critere(StatsAnnee *s, int critere)
{
    if (critere == 0) {
        return s->nb_accidents;
    } else if (critere == 1) {
        return s->tues;
    } else if (critere == 2) {
        return s->blesses_graves;
    } else if (critere == 3) {
        return s->blesses_legers;
    }
    return s->blesses_graves + s->blesses_legers;
}
 
/* Pour chaque critere : annee avec la plus petite et la plus grande valeur.
   Les annees sans aucun accident dans le fichier sont ignorees.
   En cas d'egalite, c'est la premiere annee qui est gardee. */
void annee_meilleure_pire(void)
{
    char *noms[NB_CRITERES] = {"Accidents", "Tues", "Blesses graves",
                               "Blesses legers", "Total blesses"};
    int c, i, meilleure, pire;
    int trouve = 0;
    unsigned int v;
    char txt_meilleure[32];
    char txt_pire[32];
 
    for (i = 0; i < NB_ANNEES; i++) {
        if (stats[i].nb_accidents > 0) {
            trouve = 1;
        }
    }
    if (trouve == 0) {
        printf("Aucune donnee disponible.\n");
        return;
    }
 
    printf("\n" GRAS "===== MEILLEURE ET PIRE ANNEE =====" RESET "\n");
    printf("(meilleure = valeur la plus basse, pire = la plus haute)\n\n");
    printf("%-16s | %-20s | %-20s\n", "Critere", "Meilleure annee", "Pire annee");
    printf("-----------------+----------------------+---------------------\n");
 
    for (c = 0; c < NB_CRITERES; c++) {
        meilleure = -1;
        pire = -1;
        for (i = 0; i < NB_ANNEES; i++) {
            if (stats[i].nb_accidents > 0) {
                v = valeur_critere(&stats[i], c);
                if (meilleure == -1 || v < valeur_critere(&stats[meilleure], c)) {
                    meilleure = i;
                }
                if (pire == -1 || v > valeur_critere(&stats[pire], c)) {
                    pire = i;
                }
            }
        }
        /* Texte construit d'abord, pour que le padding ne compte pas les couleurs */
        snprintf(txt_meilleure, sizeof(txt_meilleure), "%d (%u)",
                 ANNEE_MIN + meilleure, valeur_critere(&stats[meilleure], c));
        snprintf(txt_pire, sizeof(txt_pire), "%d (%u)",
                 ANNEE_MIN + pire, valeur_critere(&stats[pire], c));
        printf("%-16s | " VERT "%-20s" RESET " | " ROUGE "%-20s" RESET "\n",
               noms[c], txt_meilleure, txt_pire);
    }
}
 
/* ---------- Menu ---------- */
 
void menu_annee(void)
{
    char saisie[32];
    int choix = -1;
    int annee;
 
    while (choix != 0) {
        printf("\n--- Statistiques par annee ---\n");
        printf("1. Consulter une annee\n");
        printf("2. Meilleure et pire annee\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
 
        if (fgets(saisie, 32, stdin) == NULL) {
            choix = 0;
        } else if (sscanf(saisie, "%d", &choix) != 1) {
            printf("Saisie invalide : entrez un nombre.\n");
            choix = -1;
        } else if (choix == 1) {
            printf("Annee a consulter (%d-%d) : ", ANNEE_MIN, ANNEE_MAX);
            if (fgets(saisie, 32, stdin) == NULL) {
                choix = 0;
            } else if (sscanf(saisie, "%d", &annee) != 1) {
                printf("Saisie invalide : entrez un nombre.\n");
            } else {
                annee_afficher(annee);
            }
        } else if (choix == 2) {
            annee_meilleure_pire();
        } else if (choix != 0) {
            printf("Choix invalide.\n");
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
