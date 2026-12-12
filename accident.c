#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "accident.h"

#define AGE_INCONNU 255
#define ID_MAX 99999999

/* cle de recherche ex: annee 2005 et id 1 donnent 200500000001 */
unsigned long long creer_cle(int annee, int id_collision)
{
    return (unsigned long long)annee * 100000000 + id_collision;
}

/*fonction de l'AVL */

int obtenir_hauteur(NoeudAccident *n)
{
    if (n == NULL) {
        return 0;
    }
    return n->hauteur;
}

void maj_hauteur(NoeudAccident *n)
{
    int hg = obtenir_hauteur(n->gauche);
    int hd = obtenir_hauteur(n->droit);

    if (hg > hd) {
        n->hauteur = hg + 1;
    } else {
        n->hauteur = hd + 1;
    }
}


int equilibre(NoeudAccident *n)
{
    if (n == NULL) {
        return 0;
    }
    return obtenir_hauteur(n->gauche) - obtenir_hauteur(n->droit);
}

NoeudAccident *rotation_droite(NoeudAccident *y)
{
    NoeudAccident *x = y->gauche;

    y->gauche = x->droit;
    x->droit = y;
    maj_hauteur(y);
    maj_hauteur(x);
    return x;
}

NoeudAccident *rotation_gauche(NoeudAccident *x)
{
    NoeudAccident *y = x->droit;

    x->droit = y->gauche;
    y->gauche = x;
    maj_hauteur(x);
    maj_hauteur(y);
    return y;
}

/* reequillibre l'arbre apres une insertion */
NoeudAccident *reequilibrer(NoeudAccident *n)
{
    int eq;

    maj_hauteur(n);
    eq = equilibre(n);

    if (eq > 1) {
        if (equilibre(n->gauche) < 0) {
            n->gauche = rotation_gauche(n->gauche);
        }
        return rotation_droite(n);
    }
    if (eq < -1) {
        if (equilibre(n->droit) > 0) {
            n->droit = rotation_droite(n->droit);
        }
        return rotation_gauche(n);
    }
    return n;
}

/* listes de vehicules et de victimes */

/* ajoute une victime et le range dans le bon vehicule */
void ajouter_victime(NoeudAccident *n, Enregistrement *e)
{
    Vehicule **pv = &n->vehicules;
    Victime **pw;
    Vehicule *vehicule;
    Victime *victime;
    int age;

    while (*pv != NULL && strcmp((*pv)->id_vehicule, e->id_vehicule) != 0) {
        pv = &(*pv)->suivant;
    }
    /* cree le vehicule s'il n'existe pas  */
    if (*pv == NULL) {
        vehicule = malloc(sizeof(Vehicule));
        if (vehicule == NULL) {
            quitter_erreur("memoire insuffisante");
        }
        strcpy(vehicule->id_vehicule, e->id_vehicule);
        vehicule->trajet = e->trajet;
        vehicule->victimes = NULL;
        vehicule->suivant = NULL;
        *pv = vehicule;
    }

    /* cree la victime */
    victime = malloc(sizeof(Victime));
    if (victime == NULL) {
        quitter_erreur("memoire insuffisante");
    }
    age = e->annee - e->annee_naissance;
    if (age < 0 || age >= AGE_INCONNU) {
        victime->age = AGE_INCONNU;
    } else {
        victime->age = age;
    }
    victime->type_usager = e->type_usager;
    victime->genre = e->genre;
    victime->gravite = e->gravite;
    victime->suivant = NULL;
/* ajoute la victime a la fin de la liste des victimes du vehicule */
    pw = &(*pv)->victimes;
    while (*pw != NULL) {
        pw = &(*pw)->suivant;
    }
    *pw = victime;
}

/*insertion et recherche */

NoeudAccident *inserer_rec(NoeudAccident *n, unsigned long long cle, Enregistrement *e)
{
    /*cree le noeud de l'accident */
    if (n == NULL) {
        n = malloc(sizeof(NoeudAccident));
        if (n == NULL) {
            quitter_erreur("memoire insuffisante");
        }
        n->cle = cle;
        n->hauteur = 1;
        n->vehicules = NULL;
        n->gauche = NULL;
        n->droit = NULL;
        ajouter_victime(n, e);
        return n;
    }

    if (cle < n->cle) {
        n->gauche = inserer_rec(n->gauche, cle, e);
    } else if (cle > n->cle) {
        n->droit = inserer_rec(n->droit, cle, e);
    } else {
        /* accident present on ajoute juste la victime */
        ajouter_victime(n, e);
        return n;
    }
    return reequilibrer(n);
}
/* ajoute la victime a la fin de la liste des victimes du vehicule */
NoeudAccident *accident_inserer(NoeudAccident *racine, Enregistrement *e)
{
    if (e->id_collision > ID_MAX) {
        quitter_erreur("identifiant d'accident trop grand");
    }
    return inserer_rec(racine, creer_cle(e->annee, e->id_collision), e);
}
/* cherche un accident avec sa cle */
NoeudAccident *accident_chercher(NoeudAccident *racine, unsigned long long cle)
{
    while (racine != NULL && racine->cle != cle) {
        if (cle < racine->cle) {
            racine = racine->gauche;
        } else {
            racine = racine->droit;
        }
    }
    return racine;
}

/* affichage */

/* type de trajet */
char *nom_trajet(int trajet)
{
    if (trajet == 1) {
        return "Domicile - travail";
    } else if (trajet == 2) {
        return "Domicile - ecole";
    } else if (trajet == 3) {
        return "Courses";
    } else if (trajet == 4) {
        return "Deplacement professionnel";
    } else if (trajet == 5) {
        return "Loisirs";
    } else if (trajet == -1 || trajet == 0) {
        return "Non renseigne";
    }
    return "Autre";
}
/*type d'usager */
char *nom_type(int type)
{
    if (type == 1) {
        return "Conducteur";
    } else if (type == 2) {
        return "Passager";
    } else if (type == 3) {
        return "Pieton";
    }
    return "Autre";
}
/* homme ou femme */
char *nom_genre(int genre)
{
    if (genre == 1) {
        return "Masculin";
    } else if (genre == 2) {
        return "Feminin";
    }
    return "Non renseigne";
}
/* type de gravite(blesses graves,legers...) */
char *nom_gravite(int gravite)
{
    if (gravite == 1) {
        return "Indemne";
    } else if (gravite == 2) {
        return "Tue";
    } else if (gravite == 3) {
        return "Blesse grave";
    } else if (gravite == 4) {
        return "Blesse leger";
    }
    return "Non renseigne";
}
/* affiche les vehicules et victimes d'un accident*/
void accident_afficher(NoeudAccident *noeud)
{
    Vehicule *v;
    Victime *w;
    int num;

    printf("\n===== Accident %llu =====\n", noeud->cle);
    for (v = noeud->vehicules; v != NULL; v = v->suivant) {
        printf("\nVehicule %s - trajet : %s\n", v->id_vehicule, nom_trajet(v->trajet));
        num = 1;
        for (w = v->victimes; w != NULL; w = w->suivant) {
            if (w->age == AGE_INCONNU) {
                printf("  Victime %d : age inconnu", num);
            } else {
                printf("  Victime %d : %d ans", num, w->age);
            }
            printf(", %s, %s, %s\n", nom_type(w->type_usager),
                   nom_genre(w->genre), nom_gravite(w->gravite));
            num++;
        }
    }
}

/* Liberation de la memoire  */

/* libere la liste des vehicules et de leurs victimes */
void liberer_vehicules(Vehicule *v)
{
    Vehicule *v_suivant;
    Victime *w;
    Victime *w_suivant;

    while (v != NULL) {
        v_suivant = v->suivant;
        w = v->victimes;
        while (w != NULL) {
            w_suivant = w->suivant;
            free(w);
            w = w_suivant;
        }
        free(v);
        v = v_suivant;
    }
}
/* libere l'arbre */
void accident_liberer(NoeudAccident *racine)
{
    if (racine != NULL) {
        accident_liberer(racine->gauche);
        accident_liberer(racine->droit);
        liberer_vehicules(racine->vehicules);
        free(racine);
    }
}

/* menu CRASH_DATA */
/* demande une annee et un identifiant et affiche l'accident */
void menu_accident(NoeudAccident *racine)
{
    char saisie[32];
    int annee, id;
    int fini = 0;
    NoeudAccident *noeud;

    while (fini == 0) {
        printf("\nAnnee de l'accident (0 pour quitter) : ");
        if (fgets(saisie, 32, stdin) == NULL) {
            fini = 1;
        } else if (sscanf(saisie, "%d", &annee) != 1 || annee < 0) {
            printf("Annee invalide.\n");
        } else if (annee == 0) {
            fini = 1;
        } else {
            printf("Identifiant de l'accident : ");
            if (fgets(saisie, 32, stdin) == NULL) {
                fini = 1;
            } else if (sscanf(saisie, "%d", &id) != 1 || id < 0 || id > ID_MAX) {
                printf("Identifiant invalide.\n");
            } else {
                noeud = accident_chercher(racine, creer_cle(annee, id));
                if (noeud == NULL) {
                    printf("Aucun accident ne correspond a cette recherche (rappel annee valide entre 2005 et 2024)\n");
                } else {
                    accident_afficher(noeud);
                }
            }
        }
    }
}

/* lance le mode */
void lancer_accident(char *chemin)
{
    FILE *fichier = ouvrir_fichier(chemin);
    Enregistrement e;
    NoeudAccident *racine = NULL;

    while (lire_enregistrement(fichier, &e)) {
        racine = accident_inserer(racine, &e);
    }
    fclose(fichier);
    menu_accident(racine);
    accident_liberer(racine);
}