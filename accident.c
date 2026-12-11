#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "accident.h"

#define AGE_INCONNU 255
#define ID_MAX 99999999

/* Une victime d'un vehicule (liste chainee) */
typedef struct Victime {
    struct Victime *suivant;
    uint8_t age;
    uint8_t type_usager;
    uint8_t genre;
    uint8_t gravite;
} Victime;

/* Un vehicule d'un accident (liste chainee), avec ses victimes */
typedef struct Vehicule {
    struct Vehicule *suivant;
    Victime *victimes;
    char id_vehicule[4];
    int8_t trajet;
} Vehicule;


struct NoeudAccident {
    uint64_t cle;                    
    struct NoeudAccident *gauche;
    struct NoeudAccident *droit;
    Vehicule *vehicules;
    int8_t hauteur;
};


uint64_t creer_cle(uint16_t annee, uint32_t id_collision)
{
    return (uint64_t)annee * 100000000ULL + id_collision;
}


static int hauteur(const NoeudAccident *n)
{
    return (n == NULL) ? 0 : n->hauteur;
}

static void maj_hauteur(NoeudAccident *n)
{
    int hg = hauteur(n->gauche);
    int hd = hauteur(n->droit);

    n->hauteur = (int8_t)((hg > hd ? hg : hd) + 1);
}


static int equilibre(const NoeudAccident *n)
{
    return (n == NULL) ? 0 : hauteur(n->gauche) - hauteur(n->droit);
}

static NoeudAccident *rotation_droite(NoeudAccident *y)
{
    NoeudAccident *x = y->gauche;

    y->gauche = x->droit;
    x->droit = y;
    maj_hauteur(y);
    maj_hauteur(x);
    return x;
}

static NoeudAccident *rotation_gauche(NoeudAccident *x)
{
    NoeudAccident *y = x->droit;

    x->droit = y->gauche;
    y->gauche = x;
    maj_hauteur(x);
    maj_hauteur(y);
    return y;
}

static NoeudAccident *reequilibrer(NoeudAccident *n)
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

static void ajouter_victime(NoeudAccident *n, const Enregistrement *e)
{
    Vehicule **pv = &n->vehicules;
    Victime **pw;
    Victime *victime;
    int age;

  
    while (*pv != NULL && strcmp((*pv)->id_vehicule, e->id_vehicule) != 0) {
        pv = &(*pv)->suivant;
    }
   
    if (*pv == NULL) {
        *pv = calloc(1, sizeof(Vehicule));
        if (*pv == NULL) {
            quitter_erreur("memoire insuffisante");
        }
        strncpy((*pv)->id_vehicule, e->id_vehicule, 3);
        (*pv)->id_vehicule[3] = '\0';
        (*pv)->trajet = e->trajet;
    }

    /* Cree la victime et la met en fin de liste */
    victime = calloc(1, sizeof(Victime));
    if (victime == NULL) {
        quitter_erreur("memoire insuffisante");
    }
    age = (int)e->annee - (int)e->annee_naissance;
    victime->age = (age >= 0 && age < AGE_INCONNU) ? (uint8_t)age : AGE_INCONNU;
    victime->type_usager = e->type_usager;
    victime->genre = e->genre;
    victime->gravite = e->gravite;

    pw = &(*pv)->victimes;
    while (*pw != NULL) {
        pw = &(*pw)->suivant;
    }
    *pw = victime;
}



static NoeudAccident *inserer_rec(NoeudAccident *n, uint64_t cle,
                                  const Enregistrement *e)
{
    if (n == NULL) {
        n = calloc(1, sizeof(NoeudAccident));
        if (n == NULL) {
            quitter_erreur("memoire insuffisante");
        }
        n->cle = cle;
        n->hauteur = 1;
        ajouter_victime(n, e);
        return n;
    }
    if (cle < n->cle) {
        n->gauche = inserer_rec(n->gauche, cle, e);
    } else if (cle > n->cle) {
        n->droit = inserer_rec(n->droit, cle, e);
    } else {
        /* Accident deja dans l'arbre : on ajoute juste la victime */
        ajouter_victime(n, e);
        return n;
    }
    return reequilibrer(n);
}

NoeudAccident *accident_inserer(NoeudAccident *racine, const Enregistrement *e)
{
    if (e->id_collision > ID_MAX) {
        quitter_erreur("identifiant d'accident trop grand");
    }
    return inserer_rec(racine, creer_cle(e->annee, e->id_collision), e);
}

NoeudAccident *accident_chercher(NoeudAccident *racine, uint64_t cle)
{
    while (racine != NULL && racine->cle != cle) {
        racine = (cle < racine->cle) ? racine->gauche : racine->droit;
    }
    return racine;
}



static const char *nom_trajet(int trajet)
{
    switch (trajet) {
    case 1:  return "Domicile - travail";
    case 2:  return "Domicile - ecole";
    case 3:  return "Courses";
    case 4:  return "Deplacement professionnel";
    case 5:  return "Loisirs";
    case -1:
    case 0:  return "Non renseigne";
    default: return "Autre";
    }
}

static const char *nom_type(int type)
{
    switch (type) {
    case 1:  return "Conducteur";
    case 2:  return "Passager";
    case 3:  return "Pieton";
    default: return "Autre";
    }
}

static const char *nom_genre(int genre)
{
    switch (genre) {
    case 1:  return "Masculin";
    case 2:  return "Feminin";
    default: return "Non renseigne";
    }
}

static const char *nom_gravite(int gravite)
{
    switch (gravite) {
    case 1:  return "Indemne";
    case 2:  return "Tue";
    case 3:  return "Blesse grave";
    case 4:  return "Blesse leger";
    default: return "Non renseigne";
    }
}

void accident_afficher(const NoeudAccident *noeud)
{
    const Vehicule *v;
    const Victime *w;
    int num;

    printf("\n===== Accident %llu =====\n", (unsigned long long)noeud->cle);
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

static void liberer_vehicules(Vehicule *v)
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

void accident_liberer(NoeudAccident *racine)
{
    if (racine == NULL) {
        return;
    }
    accident_liberer(racine->gauche);
    accident_liberer(racine->droit);
    liberer_vehicules(racine->vehicules);
    free(racine);
}


static int saisir(const char *question, long *valeur)
{
    char saisie[32];

    printf("%s", question);
    if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
        return 0;
    }
    if (sscanf(saisie, "%ld", valeur) != 1) {
        return -1;
    }
    return 1;
}

static void menu_accident(NoeudAccident *racine)
{
    long annee, id;
    int etat;
    NoeudAccident *noeud;

    while (1) {
        etat = saisir("\nAnnee de l'accident (0 pour quitter) : ", &annee);
        if (etat == 0 || (etat == 1 && annee == 0)) {
            break;
        }
        if (etat == -1 || annee < 0 || annee > 65535) {
            printf("Annee invalide.\n");
            continue;
        }
        etat = saisir("Identifiant de l'accident : ", &id);
        if (etat == 0) {
            break;
        }
        if (etat == -1 || id < 0 || id > ID_MAX) {
            printf("Identifiant invalide.\n");
            continue;
        }
        noeud = accident_chercher(racine, creer_cle((uint16_t)annee, (uint32_t)id));
        if (noeud == NULL) {
            printf("Aucun accident ne correspond a cette recherche.\n");
        } else {
            accident_afficher(noeud);
        }
    }
}


void lancer_accident(const char *chemin)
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
