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
    /* strtol laisse end juste après le nombre lu. On doit y trouver le séparateur
       entre deux colonnes, ou la fin du texte après la neuvième. */
    for (int i = 0; i < 9; i++) {
        char *end;
        long value;
        char separator = ';';
        if (i == 8) {
            separator = '\0';
        }

        errno = 0;
        value = strtol(cursor, &end, 10);
        if (cursor == end || errno == ERANGE || value < INT_MIN || value > INT_MAX ||
            *end != separator) {
            fprintf(stderr, "Ligne %zu : colonne %d invalide ou manquante.\n", line_number, i + 1);
            return -1;
        }
        values[i] = (int)value;
        if (i < 8) {
            cursor = end + 1;
        }
    }
    row->year = values[0];
    row->collision_id = values[1];
    row->vehicle_id = values[2];
    row->location = values[3];
    row->user_type = values[4];
    row->severity = values[5];
    row->gender = values[6];
    row->birth_year = values[7];
    row->purpose = values[8];
    return 1;
}

int estimated_age(const CsvRow *row)
{
    if (row->birth_year <= 0 || row->birth_year > row->year) {
        return -1;
    }
    int age = row->year - row->birth_year;
    if (age > 120) {
        return -1;
    }
    return age;
}

unsigned char category_code(int value, int maximum)
{
    if (value < 1 || value > maximum) {
        return 0;
    }
    return (unsigned char)value;
}
