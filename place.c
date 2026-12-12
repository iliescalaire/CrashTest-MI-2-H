#include <stdio.h>
#include "place.h"

#define GRAVITE_TUE 2
#define PLACE_CONDUCTEUR 1
#define PLACE_AVANT 2
#define PLACE_PIETON 10
#define LARGEUR_BARRE 40
/* Codes de couleur du terminal */
#define RESET "\033[0m"
#define GRAS  "\033[1m"
#define ROUGE "\033[31m"

/* Compte la victime de la ligne e si elle est decedee */
void place_ajouter(StatsPlace *s, Enregistrement *e)
{
    if (e->gravite != GRAVITE_TUE) {
        return;
    }

    s->total++;
    if (e->place == PLACE_CONDUCTEUR) {
        s->conducteur++;
    } else if (e->place == PLACE_AVANT) {
        s->avant++;
    } else if (e->place == PLACE_PIETON) {
        s->pieton++;
    } else {
        s->autres++;
    }
}

/* Affiche une ligne : nom, nombre, pourcentage et barre de # */
void afficher_ligne(char *nom, unsigned int nb, unsigned int total, char *couleur)
{
    double pct = 100.0 * nb / total;
    int longueur = (int)(pct * LARGEUR_BARRE / 100.0);
    int i;

    printf("%s%-22s" RESET " %9u  %6.2f%%  %s", couleur, nom, nb, pct, couleur);
    for (i = 0; i < longueur; i++) {
        printf("#");
    }
    printf(RESET "\n");
}

void place_afficher(StatsPlace *s)
{
    if (s->total == 0) {
        printf("Aucune personne decedee dans le fichier.\n");
        return;
    }

    printf("\n" GRAS "===== PLACE DU MORT =====" RESET "\n");
    printf("Personnes decedees : %u (= 100 %%)\n\n", s->total);
    printf("%-22s %9s  %7s\n", "Place", "Nombre", "Part");
    printf("------------------------------------------------------\n");
    afficher_ligne("Conducteur", s->conducteur, s->total, "");
    afficher_ligne("Passager avant", s->avant, s->total, ROUGE GRAS);
    afficher_ligne("Pieton", s->pieton, s->total, "");
    afficher_ligne("Autres places", s->autres, s->total, "");
    printf("------------------------------------------------------\n");
    printf("\nPlace du copilote (passager avant) : "
           GRAS "%.2f %%" RESET " des personnes decedees.\n",
           100.0 * s->avant / s->total);
}

/* Lance tout le mode PLACE_DU_MORT */
void lancer_place(char *chemin)
{
    FILE *fichier = ouvrir_fichier(chemin);
    Enregistrement e;
    StatsPlace stats = {0, 0, 0, 0, 0};

    while (lire_enregistrement(fichier, &e)) {
        place_ajouter(&stats, &e);
    }
    fclose(fichier);
    place_afficher(&stats);
}
