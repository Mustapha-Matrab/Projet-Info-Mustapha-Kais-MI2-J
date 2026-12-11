#include "age_data.h"
#include "csv.h"
#include "input.h"

#include <stdio.h>
#include <stdlib.h>

#define TYPE_COUNT 4
#define GENDER_COUNT 3
#define BAR_WIDTH 30

typedef struct AgeNode {
    int age;
    /* Par exemple, counts[3][2] compte les piétonnes de cet âge. */
    unsigned long long counts[TYPE_COUNT][GENDER_COUNT];
    struct AgeNode *next;
} AgeNode;

static int add_person(AgeNode **first, int age, int type, int gender)
{
    AgeNode *previous = NULL;
    AgeNode *current = *first;

    /* L'ordre décroissant permet ensuite d'afficher les plus âgés en premier. */
    while (current != NULL && current->age > age) {
        previous = current;
        current = current->next;
    }
    if (current == NULL || current->age != age) {
        AgeNode *new_node = calloc(1, sizeof *new_node);
        if (new_node == NULL) {
            return 0;
        }
        new_node->age = age;
        new_node->next = current;
        if (previous == NULL) {
            /* Un nouvel âge en tête change le premier maillon de la liste. */
            *first = new_node;
        } else {
            previous->next = new_node;
        }
        current = new_node;
    }
    current->counts[type][gender]++;
    return 1;
}

static void free_ages(AgeNode *first)
{
    while (first != NULL) {
        AgeNode *next = first->next;
        free(first);
        first = next;
    }
}

/* Une ligne de la pyramide représente un âge et une catégorie de la vue choisie. */
static unsigned long long count_group(const AgeNode *node, int type_filter, int gender_filter,
                                      int view, int group)
{
    unsigned long long count = 0;
    for (int type = 0; type < TYPE_COUNT; type++) {
        if (type_filter != 0 && type != type_filter) {
            continue;
        }
        for (int gender = 0; gender < GENDER_COUNT; gender++) {
            if (gender_filter != 0 && gender != gender_filter) {
                continue;
            }
            int category = type;
            if (view == 1) {
                category = gender;
            }
            if (category == group) {
                count += node->counts[type][gender];
            }
        }
    }
    return count;
}

static void display_pyramid(const AgeNode *first, int view, int type_filter, int gender_filter)
{
    const char *gender_names[] = {"Genre inconnu", "Masculin", "Feminin"};
    const char *type_names[] = {"Type inconnu", "Conducteur", "Passager", "Pieton"};
    int group_count = TYPE_COUNT;
    if (view == 1) {
        group_count = GENDER_COUNT;
    }
    unsigned long long total = 0, maximum = 0;

    /* Premier passage : le total donne les pourcentages, le maximum fixe l'échelle. */
    for (const AgeNode *node = first; node != NULL; node = node->next) {
        for (int group = 0; group < group_count; group++) {
            unsigned long long count = count_group(node, type_filter, gender_filter, view, group);
            total += count;
            if (count > maximum) {
                maximum = count;
            }
        }
    }
    printf("\nPersonnes correspondant aux filtres : %llu\n", total);
    if (total == 0) {
        puts("Aucune personne a afficher.\n");
        return;
    }
    puts("Pourcentage : part de toutes les personnes correspondant aux filtres.");
    puts("Barres : la plus grande correspond a 30 #.\n");

    /* Second passage : chaque groupe non vide a une barre d'au moins un caractère. */
    for (const AgeNode *node = first; node != NULL; node = node->next) {
        for (int group = 0; group < group_count; group++) {
            unsigned long long count = count_group(node, type_filter, gender_filter, view, group);
            if (count == 0) {
                continue;
            }
            double share_of_max = (double)count / maximum;
            int width = (int)(BAR_WIDTH * share_of_max + 0.5);
            if (width == 0) {
                width = 1;
            }
            const char *label;
            if (view == 1) {
                label = gender_names[group];
            } else {
                label = type_names[group];
            }
            double percent = 100.0 * count / total;
            printf("%3d ans | %-14s | %8llu | %6.2f %% | ", node->age, label, count, percent);
            for (int i = 0; i < width; i++) {
                putchar('#');
            }
            putchar('\n');
        }
    }
    putchar('\n');
}

static void age_menu(const AgeNode *first)
{
    int view, type, gender;
    while (1) {
        puts("\nStatistiques par age :");
        puts("1 - Repartition par genre\n2 - Repartition par type d'usager\n0 - Quitter");
        if (read_choice("Votre choix : ", 2, &view) == 0 || view == 0) {
            return;
        }
        puts("\nFiltre sur le type : 0 - Tous ; 1 - Conducteurs ; 2 - Passagers ; 3 - Pietons");
        if (read_choice("Votre choix : ", 3, &type) == 0) {
            return;
        }
        puts("Filtre sur le genre : 0 - Tous ; 1 - Masculin ; 2 - Feminin");
        if (read_choice("Votre choix : ", 2, &gender) == 0) {
            return;
        }
        display_pyramid(first, view, type, gender);
    }
}

int age_data_run(FILE *file)
{
    AgeNode *first = NULL;
    CsvRow row;
    size_t lines = 0, skipped = 0;
    int status;

    while (1) {
        status = csv_read_row(file, &row, lines + 2);
        if (status != 1) {
            break;
        }
        lines++;
        int age = estimated_age(&row);
        if (age < 0) {
            skipped++;
            continue;
        }
        int type = category_code(row.user_type, 3);
        int gender = category_code(row.gender, 2);
        if (add_person(&first, age, type, gender) == 0) {
            fprintf(stderr, "Memoire insuffisante a la ligne %zu.\n", lines + 1);
            free_ages(first);
            return 1;
        }
    }
    if (status < 0) {
        free_ages(first);
        return 1;
    }
    printf("Lecture terminee : %zu lignes ; %zu ages inconnus ou incoherents ignores.\n", lines, skipped);
    puts("Age estime : annee de l'accident moins annee de naissance.");
    age_menu(first);
    free_ages(first);
    return 0;
}
