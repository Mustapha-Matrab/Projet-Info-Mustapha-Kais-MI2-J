#include "crash_data.h"
#include "avl.h"
#include "crash_lists.h"
#include "input.h"

#include <limits.h>

static void crash_menu(Accident *root)
{
    int year, id;

    while (read_choice("\nAnnée de l'accident (0 pour quitter) : ", 9999, &year)) {
        if (year == 0) {
            return;
        }
        if (read_choice("Numéro de l'accident : ", INT_MAX, &id) == 0) {
            return;
        }
        long long key = accident_key(year, id);
        Accident *accident = avl_find(root, key);
        if (accident == NULL) {
            printf("Aucun accident pour %d et le numéro %d.\n", year, id);
        } else {
            printf("\nAccident %08d de %d\n", id, year);
            print_vehicles(accident->vehicles);
        }
    }
}

int crash_data_run(FILE *file)
{
    Accident *root = NULL;
    CsvRow row;
    size_t line = 2, count = 0;
    int status;

    while (1) {
        status = csv_read_row(file, &row, line);
        if (status != 1) {
            break;
        }
        if (row.year < 1 || row.year > 9999 || row.collision_id < 0 || row.vehicle_id < 0) {
            fprintf(stderr, "Ligne %zu : année ou identifiant invalide.\n", line);
            avl_free(root);
            return 1;
        }
        Accident *accident;
        int inserted;
        /* Une rotation peut changer la racine. accident reçoit le nœud de cette ligne. */
        long long key = accident_key(row.year, row.collision_id);
        root = avl_insert(root, key, &accident, &inserted);
        if (accident == NULL) {
            fprintf(stderr, "Mémoire insuffisante pour l'accident à la ligne %zu.\n", line);
            avl_free(root);
            return 1;
        }
        if (add_person_to_vehicle(&accident->vehicles, &row) == 0) {
            fprintf(stderr, "Mémoire insuffisante à la ligne %zu.\n", line);
            avl_free(root);
            return 1;
        }
        if (inserted == 1) {
            count++;
        }
        line++;
    }
    if (status < 0) {
        avl_free(root);
        return 1;
    }
    if (count == 1) {
        puts("1 accident chargé.");
    } else {
        printf("%zu accidents chargés.\n", count);
    }
    crash_menu(root);
    avl_free(root);
    return 0;
}
