#include <stdio.h>
#include <stdlib.h>
#include "age.h"

#define AGE_MAX 120
#define MODE_TYPE 1
#define MODE_GENRE 2
#define LARGEUR_BARRE 12
/* les couleurs du terminal */
#define RESET   "\033[0m"
#define GRAS    "\033[1m"
#define BLEU    "\033[34m"
#define VERT    "\033[32m"
#define JAUNE   "\033[33m"
#define MAGENTA "\033[35m"

void ligne_separation(int nb_colonnes);

/* Ajoute une personne au maillon de son age ou le cree  */

void age_ajouter(MaillonAge **tete, Enregistrement *e)
{
    int age = e->annee - e->annee_naissance;
    MaillonAge **p = tete;
    MaillonAge *nouveau;
    int t, g;

 /* on ignore les personnes dont l'age ou le type ou le genre est inutilisable */   
    if (age < 0 || age > AGE_MAX
        || e->type_usager < 1 || e->type_usager > 3
        || e->genre < 1 || e->genre > 2) {
        return;
    }

    while (*p != NULL && (*p)->age < age) {
        p = &(*p)->suivant;
    }
 /* creation un maillon */
    if (*p == NULL || (*p)->age != age) {
        nouveau = malloc(sizeof(MaillonAge));
        if (nouveau == NULL) {
            quitter_erreur("memoire insuffisante");
        }
        nouveau->age = age;
        for (t = 0; t < 3; t++) {
            for (g = 0; g < 2; g++) {
                nouveau->nb[t][g] = 0;
            }
        }
        nouveau->suivant = *p;
        *p = nouveau;
    }

   
    (*p)->nb[e->type_usager - 1][e->genre - 1]++;
}

/* compte les personnes d'un age selon la categorie et les filtres choisis */
unsigned int compter(MaillonAge *m, int mode, int cat,
                     int filtre_type, int filtre_genre)
{
    unsigned int total = 0;
    int t, g;

    for (t = 0; t < 3; t++) {
        for (g = 0; g < 2; g++) {
            if ((filtre_type == 0 || filtre_type == t + 1)
                && (filtre_genre == 0 || filtre_genre == g + 1)
                && ((mode == MODE_TYPE && cat == t)
                    || (mode == MODE_GENRE && cat == g))) {
                total = total + m->nb[t][g];
            }
        }
    }
    return total;
}

/* affiche une ligne de tirets pour separer le tableau */
void ligne_separation(int nb_colonnes)
{
    int i, c;

    for (i = 0; i < 8; i++) {
        printf("-");
    }
    printf("+");
    for (c = 0; c < nb_colonnes; c++) {
        for (i = 0; i < 21; i++) {
            printf("-");
        }
        printf("+");
    }
    printf("\n");
}
/* affiche la pyramide des ages avec les filtres choisis */
void age_afficher(MaillonAge *tete, int mode, int filtre_type, int filtre_genre)
{
    char *noms_type[3] = {"Conducteurs", "Passagers", "Pietons"};
    char *noms_genre[2] = {"Hommes", "Femmes"};
    char *couleurs_type[3] = {BLEU, VERT, JAUNE};
    char *couleurs_genre[2] = {BLEU, MAGENTA};
    char *noms_filtre_type[4] = {"tous types", "conducteurs", "passagers", "pietons"};
    char *noms_filtre_genre[3] = {"tous genres", "hommes", "femmes"};
    char *couleur;
    MaillonAge *m;
    unsigned int total = 0;
    unsigned int somme;
    int nb_cat, debut, fin, c, i, longueur;
    double pct;

    if (mode == MODE_TYPE) {
        nb_cat = 3;
    } else {
        nb_cat = 2;
    }

   /* colonnes a afficher (une seule si filtre) */
    debut = 0;
    fin = nb_cat;
    if (mode == MODE_TYPE && filtre_type != 0) {
        debut = filtre_type - 1;
        fin = filtre_type;
    }
    if (mode == MODE_GENRE && filtre_genre != 0) {
        debut = filtre_genre - 1;
        fin = filtre_genre;
    }

    for (m = tete; m != NULL; m = m->suivant) {
        for (c = debut; c < fin; c++) {
            total = total + compter(m, mode, c, filtre_type, filtre_genre);
        }
    }
    if (total == 0) {
        printf("Aucune donnee pour ces filtres.\n");
        return;
    }

    /* affiche le titre et les filtres choisis */
    printf("\n" GRAS "===== PYRAMIDE DES AGES =====" RESET "\n");
    printf("Filtres : %s, %s\n", noms_filtre_type[filtre_type],
           noms_filtre_genre[filtre_genre]);
    printf("Groupe etudie : %u personnes (= 100 %%)\n", total);
    printf("Echelle : 1 # = 0.25 %%\n\n");

    ligne_separation(fin - debut);
    printf("%-8s|", " Age");
    for (c = debut; c < fin; c++) {
        if (mode == MODE_TYPE) {
            printf(GRAS "%s %-20s" RESET "|", couleurs_type[c], noms_type[c]);
        } else {
            printf(GRAS "%s %-20s" RESET "|", couleurs_genre[c], noms_genre[c]);
        }
    }
    printf("\n");
    ligne_separation(fin - debut);

    for (m = tete; m != NULL; m = m->suivant) {
        somme = 0;
        for (c = debut; c < fin; c++) {
            somme = somme + compter(m, mode, c, filtre_type, filtre_genre);
        }

        if (100.0 * somme / total >= 0.005) {
            printf("%3d ans |", m->age);
            for (c = debut; c < fin; c++) {
                pct = 100.0 * compter(m, mode, c, filtre_type, filtre_genre) / total;
                if (mode == MODE_TYPE) {
                    couleur = couleurs_type[c];
                } else {
                    couleur = couleurs_genre[c];
                }
                printf("%s %5.2f%% ", couleur, pct);

                /* affiche la barre de # puis des espaces pour aligner */
                longueur = (int)(pct / 0.25);
                if (longueur > LARGEUR_BARRE) {
                    longueur = LARGEUR_BARRE;
                }
                for (i = 0; i < longueur; i++) {
                    printf("#");
                }
                for (i = longueur; i < LARGEUR_BARRE; i++) {
                    printf(" ");
                }
                printf(" " RESET "|");
            }
            printf("\n");
        }
    }
    ligne_separation(fin - debut);
}
/* libere la liste chainee */
void age_liberer(MaillonAge *tete)
{
    MaillonAge *suivant;

    while (tete != NULL) {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

/* demande un nombre entre 0 et 2 ou 0 et 3 redemande si pas bon */
int lire_choix(char *question, int min, int max)
{
    char saisie[32];
    int valeur = min - 1;

    while (valeur < min || valeur > max) {
        printf("%s", question);
        if (fgets(saisie, 32, stdin) == NULL) {
            return min;
        }
        if (sscanf(saisie, "%d", &valeur) != 1) {
            valeur = min - 1;
        }
        if (valeur < min || valeur > max) {
            printf("Choix invalide.\n");
        }
    }
    return valeur;
}
/* menu:repartition par type ou par genre */
void menu_age(MaillonAge *tete)
{
    int choix, filtre_type, filtre_genre;

    do {
        printf("\n--- Statistiques par age ---\n");
        printf("1. Repartition par type de personne\n");
        printf("2. Repartition par genre\n");
        printf("0. Quitter\n");
        choix = lire_choix("Votre choix : ", 0, 2);

        if (choix == MODE_TYPE) {
           
            filtre_type = lire_choix(
                "Filtre type (0 aucun, 1 conducteur, 2 passager, 3 pieton) : ", 0, 3);
            filtre_genre = lire_choix(
                "Filtre genre (0 aucun, 1 homme, 2 femme) : ", 0, 2);
            age_afficher(tete, choix, filtre_type, filtre_genre);
        } else if (choix == MODE_GENRE) {
          
            filtre_genre = lire_choix(
                "Filtre genre (0 aucun, 1 homme, 2 femme) : ", 0, 2);
            filtre_type = lire_choix(
                "Filtre type (0 aucun, 1 conducteur, 2 passager, 3 pieton) : ", 0, 3);
            age_afficher(tete, choix, filtre_type, filtre_genre);
        }
    } while (choix != 0);
}
/*lance le mode AGE_DATA */
void lancer_age(char *chemin)
{
    FILE *fichier = ouvrir_fichier(chemin);
    Enregistrement e;
    MaillonAge *tete = NULL;

    while (lire_enregistrement(fichier, &e)) {
        age_ajouter(&tete, &e);
    }
    fclose(fichier);
    menu_age(tete);
    age_liberer(tete);
}