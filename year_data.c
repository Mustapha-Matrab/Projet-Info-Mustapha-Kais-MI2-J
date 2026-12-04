#include "year_data.h"
#include "csv.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FIRST_YEAR 2005
#define YEAR_COUNT 20

typedef struct {
    unsigned long long accidents;
    unsigned long long people;
    /* 0 : inconnue ou autre, 1 : indemne, 2 : tue, 3 : grave, 4 : leger. */
    unsigned long long severity[5];
} YearStats;

/* AVL temporaire : chaque noeud identifie un accident deja rencontre. */
typedef struct AccidentKey {
    int year, id, height;
    struct AccidentKey *left, *right;
} AccidentKey;

static int height(const AccidentKey *node)
{
    return node == NULL ? 0 : node->height;
}

static void update_height(AccidentKey *node)
{
    int left = height(node->left), right = height(node->right);
    node->height = 1 + (left > right ? left : right);
}

static AccidentKey *rotate_right(AccidentKey *node)
{
    AccidentKey *pivot = node->left;
    node->left = pivot->right;
    pivot->right = node;
    update_height(node);
    update_height(pivot);
    return pivot;
}

static AccidentKey *rotate_left(AccidentKey *node)
{
    AccidentKey *pivot = node->right;
    node->right = pivot->left;
    pivot->left = node;
    update_height(node);
    update_height(pivot);
    return pivot;
}

/* inserted : 1 si nouveau, 0 si deja present, -1 si allocation impossible. */
static AccidentKey *insert_key(AccidentKey *node, int year, int id, int *inserted)
{
    if (node == NULL) {
        node = malloc(sizeof *node);
        if (node == NULL) {
            *inserted = -1;
            return NULL;
        }
        *node = (AccidentKey){year, id, 1, NULL, NULL};
        *inserted = 1;
        return node;
    }
    if (year == node->year && id == node->id) {
        *inserted = 0;
        return node;
    }
    if (year < node->year || (year == node->year && id < node->id)) {
        node->left = insert_key(node->left, year, id, inserted);
    } else {
        node->right = insert_key(node->right, year, id, inserted);
    }
    if (*inserted != 1) return node;
    update_height(node);
    int balance = height(node->left) - height(node->right);
    if (balance > 1) {
        if (height(node->left->right) > height(node->left->left))
            node->left = rotate_left(node->left);
        return rotate_right(node);
    }
    if (balance < -1) {
        if (height(node->right->left) > height(node->right->right))
            node->right = rotate_right(node->right);
        return rotate_left(node);
    }
    return node;
}

static void free_keys(AccidentKey *node)
{
    if (node != NULL) {
        free_keys(node->left);
        free_keys(node->right);
        free(node);
    }
}

static void display_year(int year, const YearStats *stats)
{
    printf("\nStatistiques pour %d\n", year);
    printf("Accidents : %llu\nPersonnes impliquees : %llu\n", stats->accidents, stats->people);
    printf("Indemnes : %llu\nTues : %llu\nBlesses graves : %llu\nBlesses legers : %llu\n",
           stats->severity[1], stats->severity[2], stats->severity[3], stats->severity[4]);
    printf("Gravite inconnue ou autre : %llu\n\n", stats->severity[0]);
}

static void year_menu(const YearStats stats[YEAR_COUNT])
{
    char input[128];
    for (;;) {
        char *end;
        long year;
        printf("Annee entre 2005 et 2024 (0 pour quitter) : ");
        fflush(stdout);
        if (fgets(input, sizeof input, stdin) == NULL) {
            putchar('\n');
            return;
        }
        if (strchr(input, '\n') == NULL && !feof(stdin)) {
            int c = getchar();
            if (c != EOF && c != '\n') {
                while ((c = getchar()) != '\n' && c != EOF) {}
                puts("Saisie trop longue.");
                continue;
            }
        }
        errno = 0;
        year = strtol(input, &end, 10);
        if (end == input) {
            puts("Saisis une annee valide, ou 0 pour quitter.");
            continue;
        }
        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') end++;
        if (*end != '\0' || errno == ERANGE ||
            (year != 0 && (year < FIRST_YEAR || year >= FIRST_YEAR + YEAR_COUNT))) {
            puts("Saisis une annee valide, ou 0 pour quitter.");
        } else if (year == 0) {
            return;
        } else {
            display_year((int)year, &stats[year - FIRST_YEAR]);
        }
    }
}

int year_data_run(FILE *file)
{
    YearStats stats[YEAR_COUNT] = {0};
    AccidentKey *seen = NULL;
    CsvRow row;
    size_t lines = 0, ignored = 0;
    int status;

    while ((status = csv_read_row(file, &row, lines + 2)) == 1) {
        int inserted = 0;
        lines++;
        if (row.year < FIRST_YEAR || row.year >= FIRST_YEAR + YEAR_COUNT) {
            ignored++;
            continue;
        }
        YearStats *current = &stats[row.year - FIRST_YEAR];
        seen = insert_key(seen, row.year, row.collision_id, &inserted);
        if (inserted < 0) {
            fprintf(stderr, "Memoire insuffisante a la ligne %zu.\n", lines + 1);
            free_keys(seen);
            return 1;
        }
        current->accidents += (unsigned)inserted;
        current->people++;
        current->severity[row.severity >= 1 && row.severity <= 4 ? row.severity : 0]++;
    }
    free_keys(seen);
    if (status < 0) return 1;
    printf("Lecture terminee : %zu lignes de personnes.", lines);
    if (ignored != 0) printf(" %zu lignes hors de 2005-2024 ignorees.", ignored);
    putchar('\n');
    year_menu(stats);
    return 0;
}
