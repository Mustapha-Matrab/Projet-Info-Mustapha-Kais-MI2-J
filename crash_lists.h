#ifndef CRASH_LISTS_H
#define CRASH_LISTS_H

#include "csv.h"

typedef struct Vehicle Vehicle;

int add_person_to_vehicle(Vehicle **vehicles, const CsvRow *row);
void print_vehicles(const Vehicle *vehicles);
void free_vehicles(Vehicle *vehicles);

#endif
