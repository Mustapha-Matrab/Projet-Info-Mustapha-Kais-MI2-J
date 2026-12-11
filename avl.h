#ifndef AVL_H
#define AVL_H

struct Vehicle;

typedef struct Accident {
    long long key;
    int height;
    struct Accident *left, *right;
    struct Vehicle *vehicles;
} Accident;

long long accident_key(int year, int id);
/* Renvoie la racine après insertion. entry désigne l'accident trouvé ou créé,
   ou vaut NULL si l'allocation a échoué. inserted vaut 1 pour un nouvel accident. */
Accident *avl_insert(Accident *root, long long key, Accident **entry, int *inserted);
Accident *avl_find(Accident *root, long long key);
/* Libère chaque accident avec les véhicules et les personnes qui lui sont associés. */
void avl_free(Accident *root);

#endif
