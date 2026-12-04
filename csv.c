#include "csv.h"

#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 512

/* Verifie egalement qu'une ligne trop longue n'est pas lue en plusieurs fois. */
static int read_line(FILE *file, char *line, size_t size, size_t line_number)
{
    if (fgets(line, (int)size, file) == NULL) {
        if (ferror(file)) {
            fprintf(stderr, "Erreur de lecture du fichier a la ligne %zu.\n", line_number);
            return -1;
        }
        return 0;
    }
    if (strchr(line, '\n') == NULL && !feof(file)) {
        int next = fgetc(file);
        if (next != EOF) {
            fprintf(stderr, "Ligne %zu trop longue.\n", line_number);
            return -1;
        }
        if (ferror(file)) {
            fprintf(stderr, "Erreur de lecture du fichier a la ligne %zu.\n", line_number);
            return -1;
        }
    }
    line[strcspn(line, "\r\n")] = '\0';
    return 1;
}

int csv_read_header(FILE *file)
{
    char line[LINE_SIZE];
    const char *expected = "year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose";
    int status = read_line(file, line, sizeof line, 1);

    if (status != 1 || strcmp(line, expected) != 0) {
        fprintf(stderr, "En-tete CSV absent ou incorrect.\n");
        return 0;
    }
    return 1;
}

int csv_read_row(FILE *file, CsvRow *row, size_t line_number)
{
    char line[LINE_SIZE];
    char *cursor = line;
    int values[9];
    int status = read_line(file, line, sizeof line, line_number);

    if (status != 1) {
        return status;
    }
    for (int i = 0; i < 9; i++) {
        char *end;
        long value;

        errno = 0;
        value = strtol(cursor, &end, 10);
        if (cursor == end || errno == ERANGE || value < INT_MIN || value > INT_MAX ||
            (i < 8 ? *end != ';' : *end != '\0')) {
            fprintf(stderr, "Ligne %zu : colonne %d invalide ou manquante.\n", line_number, i + 1);
            return -1;
        }
        values[i] = (int)value;
        cursor = end + (i < 8 ? 1 : 0);
    }
    *row = (CsvRow){values[0], values[1], values[2], values[3], values[4],
                    values[5], values[6], values[7], values[8]};
    return 1;
}
