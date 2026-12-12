# CrashTech-MI-2-H

Programme en C qui calcule des statistiques sur les accidents de la route en France (2005-2024) à partir d'un fichier CSV

-Compiler:
make

-Lancer le programme:
./crashTech NOM_DU_MODE nomfichier.csv

Le fichier CSV doit avoir le format :
year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose

-Modes:

1)YEAR_DATA: statistiques par année (tableau statique)
- un menu demande une année entre 2005 et 2024.
- affiche le nombre d'accidents et le nombre de victimes par gravité (indemnes, tués, blessés graves, blessés légers)
- consultation de la meilleure et de la pire année (option du menu)
- Tapez 0 pour quitter.

2)AGE_DATA: pyramide des âges (liste chainee)
- choisissez la répartition par type de personne (conducteur, passager, piéton) ou par genre
- ajoutez des filtres exemple les femmes piétonnes.
- affiche les pourcentages par âge avec des hashtags.
- Tapez 0 pour quitter.

3)CRASH_DATA : fiche d'un accident (AVL)
- saisissez l'année et l'identifiant d'un accident.
- affiche les véhicules, leurs victimes (âge, type, genre, gravité) et le type de trajet.
- affiche un message d'erreur si aucun accident ne correspond.
- Tapez 0 à la question de l'année pour quitter.

4)PLACE_DU_MORT : pourcentage de personnes décédées qui étaient à la place de passager avant.

 
-Exemple lancement programme


./crashTech YEAR_DATA data.csv
./crashTech AGE_DATA data.csv
./crashTech CRASH_DATA data.csv
./crashTech PLACE_DU_MORT data.csv

-Organisation du code

main.c ; Lit les arguments et lance le bon mode 
lecture.c / lecture.h ; Lecture du CSV et gestion des erreurs 
annee.c/ annee.h ; Mode YEAR_DATA 
age.c / age.h ; Mode AGE_DATA 
accident.c / accident.h ; Mode CRASH_DATA 
Makefile ; Compilation et nettoyage 

SALHI ILIES, NAMANE YANIS, FARHAT ADAM 2026-2027
