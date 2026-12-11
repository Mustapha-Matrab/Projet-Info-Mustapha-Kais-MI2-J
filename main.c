#include "csv.h"
#include "age_data.h"
#include "crash_data.h"
#include "year_data.h"

#include <stdio.h>
#include <string.h>

static int valid_mode(const char *mode)
{
    return strcmp(mode, "YEAR_DATA") == 0 || strcmp(mode, "AGE_DATA") == 0 ||
           strcmp(mode, "CRASH_DATA") == 0;
}

int main(int argc, char *argv[])
{
    FILE *file;
    int result;

    /* argv[1] choisit le traitement et argv[2] donne le chemin du CSV. */
    if (argc != 3 || valid_mode(argv[1]) == 0) {
        fprintf(stderr, "Utilisation : %s YEAR_DATA|AGE_DATA|CRASH_DATA fichier.csv\n", argv[0]);
        return 1;
    }
    file = fopen(argv[2], "r");
    if (file == NULL) {
        perror("Impossible d'ouvrir le fichier");
        return 1;
    }
    /* Après l'en-tête, le mode choisi commence sur la première personne. */
    if (csv_read_header(file) == 0) {
        fclose(file);
        return 1;
    }
    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        result = year_data_run(file);
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        result = age_data_run(file);
    } else {
        result = crash_data_run(file);
    }
    if (fclose(file) != 0) {
        perror("Impossible de fermer le fichier");
        return 1;
    }
    return result;
}
