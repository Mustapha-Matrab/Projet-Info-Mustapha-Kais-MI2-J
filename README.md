# Projet Crash Tech

Projet en cours : les modes `YEAR_DATA` et `AGE_DATA` sont disponibles. Le mode `CRASH_DATA` reste a implementer.

## Compiler

Dans un terminal ouvert dans ce dossier :

```sh
make
```

## Executer

```sh
./crashTech YEAR_DATA cy_crash_tech_small_sorted.csv
```

Saisir une annee entre 2005 et 2024 pour voir les statistiques, ou `0` pour quitter. Une ligne represente une personne : les accidents sont comptes une seule fois grace a leur annee et leur identifiant, meme si les lignes sont melangees. Les annees hors de 2005-2024 sont ignorees et leur nombre est affiche. Les gravites inconnues sont comptees a part.

## Statistiques par age

```sh
./crashTech AGE_DATA cy_crash_tech_small_sorted.csv
```

Choisir une repartition par genre ou par type d'usager, puis les filtres sur le type et le genre. Le programme affiche les ages du plus grand au plus petit, avec les effectifs, pourcentages et barres. Les pourcentages sont calcules sur toutes les personnes correspondant aux filtres choisis. Les barres sont proportionnelles aux effectifs, avec un maximum de 30 caracteres. Choisir `0` dans le menu principal pour quitter ; `0` dans les filtres signifie « tous », y compris les valeurs inconnues.

L'age est estime en soustrayant l'annee de naissance de l'annee d'accident : sans date de naissance exacte, il peut etre surestime d'un an. Les annees de naissance absentes ou les ages en dehors de 0 a 120 ans sont ignores et leur nombre est indique. Les types et genres inconnus sont comptes dans une categorie distincte.

Pour supprimer les fichiers produits par la compilation : `make clean`.

Le CSV doit avoir l'en-tete fourni et neuf colonnes entieres separees par des points-virgules. Une ligne invalide interrompt la lecture avec son numero. Les controles de coherence des valeurs restent a definir lors de l'implementation des traitements.
