#include "csv.h"
#include "age_data.h"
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

    if (argc != 3 || !valid_mode(argv[1])) {
        fprintf(stderr, "Utilisation : %s YEAR_DATA|AGE_DATA|CRASH_DATA fichier.csv\n", argv[0]);
        return 1;
    }
    if (strcmp(argv[1], "CRASH_DATA") == 0) {
        fprintf(stderr, "Le mode %s n'est pas encore implemente.\n", argv[1]);
        return 1;
    }
    file = fopen(argv[2], "r");
    if (file == NULL) {
        perror("Impossible d'ouvrir le fichier");
        return 1;
    }
    if (!csv_read_header(file)) {
        fclose(file);
        return 1;
    }
    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        result = year_data_run(file);
    } else {
        result = age_data_run(file);
    }
    if (fclose(file) != 0) {
        perror("Impossible de fermer le fichier");
        return 1;
    }
    return result;
}
