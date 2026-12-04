#include "age_data.h"
#include "csv.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AGE_MAX 120
#define TYPES 4
#define GENRES 3
#define TAILLE_BARRE 30

/* Un maillon pour chaque age present, classe du plus grand au plus petit. */
typedef struct Age {
    int age;
    /* Type : 0 inconnu, 1 conducteur, 2 passager, 3 pieton.
       Genre : 0 inconnu, 1 masculin, 2 feminin. */
    unsigned long long compteurs[TYPES][GENRES];
    struct Age *suivant;
} Age;

/* Cherche l'age et cree un maillon a la bonne place si necessaire. */
static int ajouter_personne(Age **liste, int age, int type, int genre)
{
    Age *precedent = NULL;
    Age *courant = *liste;

    while (courant != NULL && courant->age > age) {
        precedent = courant;
        courant = courant->suivant;
    }
    if (courant == NULL || courant->age != age) {
        Age *nouveau = calloc(1, sizeof *nouveau);
        if (nouveau == NULL) return 0;
        nouveau->age = age;
        nouveau->suivant = courant;
        if (precedent == NULL) {
            *liste = nouveau;
        } else {
            precedent->suivant = nouveau;
        }
        courant = nouveau;
    }
    courant->compteurs[type][genre]++;
    return 1;
}

static void liberer_ages(Age *liste)
{
    while (liste != NULL) {
        Age *suivant = liste->suivant;
        free(liste);
        liste = suivant;
    }
}

/* Lit un entier entierement, sans laisser une saisie invalide dans le clavier. */
static int lire_choix(const char *question, int maximum, int *choix)
{
    char ligne[128];
    for (;;) {
        char *fin;
        long valeur;
        printf("%s", question);
        fflush(stdout);
        if (fgets(ligne, sizeof ligne, stdin) == NULL) return 0;
        if (strchr(ligne, '\n') == NULL && !feof(stdin)) {
            int c = getchar();
            if (c != '\n' && c != EOF) {
                while ((c = getchar()) != '\n' && c != EOF) {}
                puts("Saisie trop longue.");
                continue;
            }
        }
        errno = 0;
        valeur = strtol(ligne, &fin, 10);
        if (fin == ligne) {
            puts("Choix invalide, recommencez.");
            continue;
        }
        while (*fin == ' ' || *fin == '\t' || *fin == '\r' || *fin == '\n') fin++;
        if (*fin != '\0' || errno == ERANGE || valeur < 0 || valeur > maximum) {
            puts("Choix invalide, recommencez.");
            continue;
        }
        *choix = (int)valeur;
        return 1;
    }
}

/* La valeur 0 dans les filtres signifie que tous les types ou genres sont inclus. */
static unsigned long long compter(const Age *maillon, int type_filtre, int genre_filtre,
                                  int vue, int categorie)
{
    unsigned long long nombre = 0;
    for (int type = 0; type < TYPES; type++) {
        for (int genre = 0; genre < GENRES; genre++) {
            if ((type_filtre == 0 || type == type_filtre) &&
                (genre_filtre == 0 || genre == genre_filtre) &&
                ((vue == 1 && genre == categorie) || (vue == 2 && type == categorie))) {
                nombre += maillon->compteurs[type][genre];
            }
        }
    }
    return nombre;
}

static void afficher_pyramide(const Age *liste, int vue, int type_filtre, int genre_filtre)
{
    const char *noms_genres[] = {"Genre inconnu", "Masculin", "Feminin"};
    const char *noms_types[] = {"Type inconnu", "Conducteur", "Passager", "Pieton"};
    const char **noms = vue == 1 ? noms_genres : noms_types;
    int categories = vue == 1 ? GENRES : TYPES;
    unsigned long long total = 0, maximum = 0;
    const Age *courant;

    /* Le total sert aux pourcentages ; le maximum sert a dessiner les barres. */
    for (courant = liste; courant != NULL; courant = courant->suivant) {
        for (int i = 0; i < categories; i++) {
            unsigned long long nombre = compter(courant, type_filtre, genre_filtre, vue, i);
            total += nombre;
            if (nombre > maximum) maximum = nombre;
        }
    }
    printf("\nPersonnes correspondant aux filtres : %llu\n", total);
    if (total == 0) {
        puts("Aucune personne a afficher.\n");
        return;
    }
    puts("Pourcentage : part de toutes les personnes correspondant aux filtres.");
    puts("Barres : la plus grande correspond a 30 #.\n");
    for (courant = liste; courant != NULL; courant = courant->suivant) {
        for (int i = 0; i < categories; i++) {
            unsigned long long nombre = compter(courant, type_filtre, genre_filtre, vue, i);
            if (nombre == 0) continue;
            /* Calcul en double pour eviter un depassement lors de la multiplication. */
            int longueur = (int)(TAILLE_BARRE * (double)nombre / (double)maximum + 0.5);
            if (longueur == 0) longueur = 1;
            printf("%3d ans | %-14s | %8llu | %6.2f %% | ", courant->age, noms[i],
                   nombre, 100.0 * (double)nombre / (double)total);
            for (int j = 0; j < longueur; j++) putchar('#');
            putchar('\n');
        }
    }
    putchar('\n');
}

static void menu_age(const Age *liste)
{
    int vue, type, genre;
    for (;;) {
        puts("\nStatistiques par age :");
        puts("1 - Repartition par genre\n2 - Repartition par type d'usager\n0 - Quitter");
        if (!lire_choix("Votre choix : ", 2, &vue) || vue == 0) return;
        puts("\nFiltre sur le type : 0 - Tous ; 1 - Conducteurs ; 2 - Passagers ; 3 - Pietons");
        if (!lire_choix("Votre choix : ", 3, &type)) return;
        puts("Filtre sur le genre : 0 - Tous ; 1 - Masculin ; 2 - Feminin");
        if (!lire_choix("Votre choix : ", 2, &genre)) return;
        afficher_pyramide(liste, vue, type, genre);
    }
}

int age_data_run(FILE *file)
{
    Age *liste = NULL;
    CsvRow ligne;
    size_t lignes = 0, ignores = 0;
    int statut;

    while ((statut = csv_read_row(file, &ligne, lignes + 2)) == 1) {
        lignes++;
        /* Le CSV ne donne pas les dates exactes : c'est une estimation de l'age. */
        long long age = (long long)ligne.year - ligne.birth_year;
        if (ligne.birth_year <= 0 || age < 0 || age > AGE_MAX) {
            ignores++;
            continue;
        }
        int type = ligne.user_type >= 1 && ligne.user_type <= 3 ? ligne.user_type : 0;
        int genre = ligne.gender >= 1 && ligne.gender <= 2 ? ligne.gender : 0;
        if (!ajouter_personne(&liste, (int)age, type, genre)) {
            fprintf(stderr, "Memoire insuffisante a la ligne %zu.\n", lignes + 1);
            liberer_ages(liste);
            return 1;
        }
    }
    if (statut < 0) {
        liberer_ages(liste);
        return 1;
    }
    printf("Lecture terminee : %zu lignes ; %zu ages inconnus ou incoherents ignores.\n", lignes, ignores);
    puts("Age estime : annee de l'accident moins annee de naissance.");
    menu_age(liste);
    liberer_ages(liste);
    return 0;
}
