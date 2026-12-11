# Projet Crash Tech

Le programme propose trois modes, `YEAR_DATA`, `AGE_DATA` et `CRASH_DATA`.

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

### Bonus « meilleure et pire année »

Dans le menu de `YEAR_DATA`, saisir `1` pour comparer les années, puis choisir un critère :
`1` pour les accidents, `2` pour les tués, `3` pour les blessés graves ou `4` pour les blessés légers.
La meilleure année est celle qui a le plus petit nombre pour le critère choisi, la pire celle qui a le plus grand.
La comparaison porte sur les années représentées dans le fichier. Une année présente avec zéro tué compte bien pour le minimum.
Les années à égalité sont toutes affichées. Le programme réutilise le tableau déjà rempli.

## Statistiques par age

```sh
./crashTech AGE_DATA cy_crash_tech_small_sorted.csv
```

Choisir une repartition par genre ou par type d'usager, puis les filtres sur le type et le genre. Le programme affiche les ages du plus grand au plus petit, avec les effectifs, pourcentages et barres. Les pourcentages sont calcules sur toutes les personnes correspondant aux filtres choisis. Les barres sont proportionnelles aux effectifs, avec un maximum de 30 caracteres. Choisir `0` dans le menu principal pour quitter ; `0` dans les filtres signifie « tous », y compris les valeurs inconnues.

L'age est estime en soustrayant l'annee de naissance de l'annee d'accident : sans date de naissance exacte, il peut etre surestime d'un an. Les annees de naissance absentes ou les ages en dehors de 0 a 120 ans sont ignores et leur nombre est indique. Les types et genres inconnus sont comptes dans une categorie distincte.

## Rechercher un accident

```sh
./crashTech CRASH_DATA cy_crash_tech_small_shuffled.csv
```

Saisir l’année, puis le numéro de l’accident. Sur ce fichier, entrer `2005` puis `1`
affiche deux véhicules et six personnes. On peut ensuite chercher un autre accident.
Entrer `0` à la question sur l’année pour quitter.

Le fichier est lu une seule fois. L’AVL retrouve l’accident par son année et son
numéro. Chaque accident contient une liste de véhicules et chaque véhicule une liste
de personnes, avec leur type, leur genre, leur âge estimé et leur gravité.
Si l’âge est inconnu, la personne figure quand même dans la fiche.
Le trajet affiché est celui du conducteur quand il est renseigné. À défaut, la fiche
indique les motifs connus des personnes associées au véhicule, ou « non renseigné ».

Pour supprimer les fichiers produits par la compilation : `make clean`.

Le CSV doit avoir l'en-tete fourni et neuf colonnes entieres separees par des points-virgules. Une ligne mal formee interrompt la lecture avec son numero.

## Essayer le bonus sur les données complètes

Les quatre petits CSV peuvent être utilisés directement. Pour accéder au grand CSV fourni dans ce dépôt, ouvrir un terminal dans le dossier du Makefile et saisir :

```sh
unzip -n donnees-completes.zip
make
./crashTech YEAR_DATA cy_crash_tech_big_shuffled.csv
```

Entrer `1` puis `1` pour comparer les années selon le nombre d’accidents.

Pour utiliser la version triée des données, extraire la seconde archive dans le même dossier :

```sh
unzip -n donnees-triees.zip
./crashTech YEAR_DATA cy_crash_tech_big_sorted.csv
```
