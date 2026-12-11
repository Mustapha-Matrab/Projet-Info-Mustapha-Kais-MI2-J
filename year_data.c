#include "year_data.h"
#include "csv.h"
#include "avl.h"
#include "input.h"

#define FIRST_YEAR 2005
#define YEAR_COUNT 20

typedef struct {
    unsigned long long accidents;
    unsigned long long people;
    /* 0 : inconnue, 1 : indemne, 2 : tué, 3 : blessé grave, 4 : blessé léger. */
    unsigned long long severity[5];
} YearStats;

static void display_year(int year, const YearStats *stats)
{
    printf("\nStatistiques pour %d\n", year);
    printf("Accidents : %llu\nPersonnes impliquees : %llu\n", stats->accidents, stats->people);
    printf("Indemnes : %llu\nTues : %llu\nBlesses graves : %llu\nBlesses legers : %llu\n",
           stats->severity[1], stats->severity[2], stats->severity[3], stats->severity[4]);
    printf("Gravite inconnue ou autre : %llu\n\n", stats->severity[0]);
}

static void compare_years(const YearStats stats[YEAR_COUNT])
{
    int choice;
    puts("\nComparer les années présentes dans le fichier, selon le nombre de :");
    puts("1 - Accidents\n2 - Tués\n3 - Blessés graves\n4 - Blessés légers\n0 - Retour");
    if (read_choice("Votre choix : ", 4, &choice) == 0 || choice == 0) {
        return;
    }

    /* Une année absente du CSV ne doit pas gagner avec un total de zéro. */
    unsigned long long totals[YEAR_COUNT] = {0};
    unsigned long long minimum = 0, maximum = 0;
    int years_found = 0;
    for (int i = 0; i < YEAR_COUNT; i++) {
        if (stats[i].people == 0) {
            continue;
        }
        if (choice == 1) {
            totals[i] = stats[i].accidents;
        } else {
            /* Les choix 2, 3 et 4 correspondent aux codes de gravité du CSV. */
            totals[i] = stats[i].severity[choice];
        }
        if (years_found == 0 || totals[i] < minimum) {
            minimum = totals[i];
        }
        if (years_found == 0 || totals[i] > maximum) {
            maximum = totals[i];
        }
        years_found++;
    }
    if (years_found == 0) {
        puts("Aucune année à comparer dans ce fichier.");
        return;
    }

    /* Ce deuxième passage affiche aussi les années à égalité. */
    const char *names[] = {"", "accidents", "tués", "blessés graves", "blessés légers"};
    printf("\nCritère : %s | Années présentes : %d\n", names[choice], years_found);
    printf("Meilleure (minimum = %llu) :", minimum);
    for (int i = 0; i < YEAR_COUNT; i++) {
        if (stats[i].people > 0 && totals[i] == minimum) {
            printf(" %d", FIRST_YEAR + i);
        }
    }
    printf("\nPire (maximum = %llu) :", maximum);
    for (int i = 0; i < YEAR_COUNT; i++) {
        if (stats[i].people > 0 && totals[i] == maximum) {
            printf(" %d", FIRST_YEAR + i);
        }
    }
    putchar('\n');
}

static void year_menu(const YearStats stats[YEAR_COUNT])
{
    int choice;
    while (read_choice("\nAnnée 2005-2024 | 1 - Comparer les années | 0 - Quitter : ",
                       FIRST_YEAR + YEAR_COUNT - 1, &choice)) {
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            compare_years(stats);
        } else if (choice >= FIRST_YEAR) {
            display_year(choice, &stats[choice - FIRST_YEAR]);
        } else {
            puts("Saisis une année entre 2005 et 2024, 1 pour comparer ou 0 pour quitter.");
        }
    }
}

int year_data_run(FILE *file)
{
    YearStats stats[YEAR_COUNT] = {0};
    Accident *seen = NULL;
    CsvRow row;
    size_t lines = 0, ignored = 0;
    int status;

    /* L'en-tête est la ligne 1. Le premier appel lit la ligne 2. */
    while (1) {
        status = csv_read_row(file, &row, lines + 2);
        if (status != 1) {
            break;
        }
        lines++;
        if (row.year < FIRST_YEAR || row.year >= FIRST_YEAR + YEAR_COUNT) {
            ignored++;
            continue;
        }
        /* La case 0 représente 2005, la case 1 représente 2006, etc. */
        YearStats *current = &stats[row.year - FIRST_YEAR];
        Accident *entry;
        int inserted;
        long long key = accident_key(row.year, row.collision_id);
        seen = avl_insert(seen, key, &entry, &inserted);
        if (entry == NULL) {
            fprintf(stderr, "Memoire insuffisante a la ligne %zu.\n", lines + 1);
            avl_free(seen);
            return 1;
        }

        /* Chaque ligne ajoute une personne. Seule une nouvelle clé ajoute un accident. */
        if (inserted == 1) {
            current->accidents++;
        }
        current->people++;
        int severity = category_code(row.severity, 4);
        current->severity[severity]++;
    }
    /* Le menu, y compris le bonus, utilise seulement le tableau des 20 années. */
    avl_free(seen);
    if (status < 0) {
        return 1;
    }
    printf("Lecture terminee : %zu lignes de personnes.", lines);
    if (ignored != 0) {
        printf(" %zu lignes hors de 2005-2024 ignorees.", ignored);
    }
    putchar('\n');
    year_menu(stats);
    return 0;
}
