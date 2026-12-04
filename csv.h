#ifndef CSV_H
#define CSV_H

#include <stddef.h>
#include <stdio.h>

/* Une ligne du fichier correspond a une personne impliquee. */
typedef struct {
    int year;
    int collision_id;
    int vehicle_id;
    int location;
    int user_type;
    int severity;
    int gender;
    int birth_year;
    int purpose;
} CsvRow;

/* Retourne 1 si l'en-tete est valide, 0 sinon. */
int csv_read_header(FILE *file);

/* Retourne 1 si une ligne est lue, 0 en fin de fichier, -1 en cas d'erreur. */
int csv_read_row(FILE *file, CsvRow *row, size_t line_number);

#endif
