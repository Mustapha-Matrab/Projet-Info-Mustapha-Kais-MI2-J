#include "crash_lists.h"

#include <stdlib.h>

typedef struct Person {
    int age;
    /* Ces petits codes tiennent chacun sur un octet. */
    unsigned char type, gender, severity, purpose;
    struct Person *next;
} Person;

struct Vehicle {
    int id;
    Person *people;
    Vehicle *next;
};

static Vehicle *get_vehicle(Vehicle **first, int id)
{
    Vehicle *previous = NULL;
    Vehicle *current = *first;

    /* Les véhicules sont classés par numéro dans la fiche de l'accident. */
    while (current != NULL && current->id < id) {
        previous = current;
        current = current->next;
    }
    if (current != NULL && current->id == id) {
        return current;
    }
    Vehicle *vehicle = malloc(sizeof *vehicle);
    if (vehicle == NULL) {
        return NULL;
    }
    vehicle->id = id;
    vehicle->people = NULL;
    vehicle->next = current;
    if (previous == NULL) {
        /* first est l'adresse de la tête : l'accident doit pointer vers ce véhicule. */
        *first = vehicle;
    } else {
        previous->next = vehicle;
    }
    return vehicle;
}

int add_person_to_vehicle(Vehicle **vehicles, const CsvRow *row)
{
    Vehicle *vehicle = get_vehicle(vehicles, row->vehicle_id);
    if (vehicle == NULL) {
        return 0;
    }
    Person *person = malloc(sizeof *person);
    if (person == NULL) {
        return 0;
    }
    person->age = estimated_age(row);
    person->type = category_code(row->user_type, 3);
    person->gender = category_code(row->gender, 2);
    person->severity = category_code(row->severity, 4);
    /* Les codes de trajet à partir de 6 signifient tous « autre ». */
    if (row->purpose >= 6) {
        person->purpose = 6;
    } else {
        person->purpose = category_code(row->purpose, 5);
    }
    /* On relie d'abord la nouvelle personne à la liste, puis elle en devient la tête. */
    person->next = vehicle->people;
    vehicle->people = person;
    return 1;
}

static void print_trips(const Person *people)
{
    const char *names[] = {"non renseigné", "domicile-travail", "domicile-école",
                           "courses", "déplacement professionnel", "loisirs", "autre"};
    int driver_trips[7] = {0};
    int all_trips[7] = {0};
    int has_driver_trip = 0;
    for (const Person *p = people; p != NULL; p = p->next) {
        all_trips[p->purpose] = 1;
        if (p->type == 1 && p->purpose != 0) {
            driver_trips[p->purpose] = 1;
            has_driver_trip = 1;
        }
    }
    /* Si le conducteur n'a rien indiqué, on affiche les autres motifs connus. */
    const int *trips = all_trips;
    if (has_driver_trip) {
        trips = driver_trips;
    }
    int printed = 0;
    for (int i = 1; i <= 6; i++) {
        if (trips[i]) {
            if (printed) {
                printf(", ");
            }
            printf("%s", names[i]);
            printed = 1;
        }
    }
    if (printed == 0) {
        printf("%s", names[0]);
    }
}

void print_vehicles(const Vehicle *vehicles)
{
    const char *types[] = {"type inconnu", "conducteur", "passager", "piéton"};
    const char *genders[] = {"genre inconnu", "masculin", "féminin"};
    const char *levels[] = {"gravité inconnue", "indemne", "tué", "blessé grave", "blessé léger"};
    for (const Vehicle *v = vehicles; v != NULL; v = v->next) {
        printf("Véhicule %d | trajet : ", v->id);
        print_trips(v->people);
        putchar('\n');
        for (const Person *p = v->people; p != NULL; p = p->next) {
            printf("  - %s | %s | ", types[p->type], genders[p->gender]);
            if (p->age < 0) {
                printf("âge inconnu");
            } else if (p->age <= 1) {
                printf("%d an", p->age);
            } else {
                printf("%d ans", p->age);
            }
            printf(" | %s\n", levels[p->severity]);
        }
    }
}

void free_vehicles(Vehicle *vehicles)
{
    while (vehicles != NULL) {
        Person *person = vehicles->people;
        while (person != NULL) {
            /* Après free, on ne pourrait plus lire person->next. */
            Person *next = person->next;
            free(person);
            person = next;
        }
        Vehicle *next = vehicles->next;
        free(vehicles);
        vehicles = next;
    }
}
