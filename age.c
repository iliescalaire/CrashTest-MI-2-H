#include <stdio.h>
#include <stdlib.h>
#include "age.h"


#define AGE_MAX 120
#define NB_TYPES 3          
#define NB_GENRES 2         
#define MODE_TYPE 1
#define MODE_GENRE 2
#define LARGEUR_BARRE 12

/* Un maillon = un age */
struct MaillonAge {
    uint32_t nb[NB_TYPES][NB_GENRES];   /* personnes par type et par genre */
    struct MaillonAge *suivant;
    uint8_t age;
};


void age_ajouter(MaillonAge **tete, const Enregistrement *e)
{
    int age = (int)e->annee - (int)e->annee_naissance;
    MaillonAge **p = tete;
    MaillonAge *nouveau;

    /* On ignore les lignes dont l'age, le type ou le genre sont inutilisables */
    if (age < 0 || age > AGE_MAX) {
        return;
    }
    if (e->type_usager < 1 || e->type_usager > NB_TYPES) {
        return;
    }
    if (e->genre < 1 || e->genre > NB_GENRES) {
        return;
    }

    while (*p != NULL && (*p)->age < age) {
        p = &(*p)->suivant;
    }
    /* Cree le maillon s'il n'existe pas encore */
    if (*p == NULL || (*p)->age != age) {
        nouveau = calloc(1, sizeof(MaillonAge));
        if (nouveau == NULL) {
            quitter_erreur("memoire insuffisante");
        }
        nouveau->age = (uint8_t)age;
        nouveau->suivant = *p;
        *p = nouveau;
    }
    (*p)->nb[e->type_usager - 1][e->genre - 1]++;
}


static uint32_t compter(const MaillonAge *m, int mode, int cat,
                        int filtre_type, int filtre_genre)
{
    uint32_t total = 0;
    int t, g;

    for (t = 0; t < NB_TYPES; t++) {
        for (g = 0; g < NB_GENRES; g++) {
            if (filtre_type != 0 && filtre_type - 1 != t) {
                continue;
            }
            if (filtre_genre != 0 && filtre_genre - 1 != g) {
                continue;
            }
            if (mode == MODE_TYPE && cat != t) {
                continue;
            }
            if (mode == MODE_GENRE && cat != g) {
                continue;
            }
            total += m->nb[t][g];
        }
    }
    return total;
}

void age_afficher(const MaillonAge *tete, int mode,
                  int filtre_type, int filtre_genre)
{
    static const char *noms_type[NB_TYPES] = {"Cond.", "Pass.", "Pieton"};
    static const char *noms_genre[NB_GENRES] = {"Homme", "Femme"};
    const MaillonAge *m;
    uint64_t total = 0;
    uint32_t somme;
    int nb_cat = (mode == MODE_TYPE) ? NB_TYPES : NB_GENRES;
    int c, i, longueur;
    double pct;
    char barre[LARGEUR_BARRE + 1];

    for (m = tete; m != NULL; m = m->suivant) {
        for (c = 0; c < nb_cat; c++) {
            total += compter(m, mode, c, filtre_type, filtre_genre);
        }
    }
    if (total == 0) {
        printf("Aucune donnee pour ces filtres.\n");
        return;
    }

    
    printf("\n===== Pyramide des ages (%% du groupe, 1 # = 0.25 %%) =====\n");
    for (m = tete; m != NULL; m = m->suivant) {
        somme = 0;
        for (c = 0; c < nb_cat; c++) {
            somme += compter(m, mode, c, filtre_type, filtre_genre);
        }
        if (100.0 * somme / total < 0.005) {
            continue;
        }

        printf("%3d ans |", m->age);
        for (c = 0; c < nb_cat; c++) {
            pct = 100.0 * compter(m, mode, c, filtre_type, filtre_genre) / total;
            longueur = (int)(pct / 0.25);
            if (longueur > LARGEUR_BARRE) {
                longueur = LARGEUR_BARRE;
            }
            for (i = 0; i < longueur; i++) {
                barre[i] = '#';
            }
            barre[longueur] = '\0';
            printf(" %-6s %5.2f%% %-*s |",
                   (mode == MODE_TYPE) ? noms_type[c] : noms_genre[c],
                   pct, LARGEUR_BARRE, barre);
        }
        printf("\n");
    }
}


void age_liberer(MaillonAge *tete)
{
    MaillonAge *suivant;

    while (tete != NULL) {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}


static int lire_choix(const char *question, int min, int max)
{
    char saisie[32];
    int valeur;

    while (1) {
        printf("%s", question);
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            return min;   /* fin de saisie : on quitte */
        }
        if (sscanf(saisie, "%d", &valeur) == 1 && valeur >= min && valeur <= max) {
            return valeur;
        }
        printf("Choix invalide.\n");
    }
}

static void menu_age(const MaillonAge *tete)
{
    int choix, filtre_type, filtre_genre;

    do {
        printf("\n--- Statistiques par age ---\n");
        printf("1. Repartition par type de personne\n");
        printf("2. Repartition par genre\n");
        printf("0. Quitter\n");
        choix = lire_choix("Votre choix : ", 0, 2);
        if (choix != 0) {
            filtre_type = lire_choix(
                "Filtre type (0 aucun, 1 conducteur, 2 passager, 3 pieton) : ", 0, 3);
            filtre_genre = lire_choix(
                "Filtre genre (0 aucun, 1 homme, 2 femme) : ", 0, 2);
            age_afficher(tete, choix, filtre_type, filtre_genre);
        }
    } while (choix != 0);
}

void lancer_age(const char *chemin)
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
