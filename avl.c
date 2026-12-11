#include "avl.h"
#include "crash_lists.h"
#include <stdlib.h>

long long accident_key(int year, int id)
{
    /* On réserve dix chiffres au numéro. LL fait le calcul en long long,
       car la clé année + numéro est trop grande pour un int. */
    return year * 10000000000LL + id;
}

static int height(const Accident *node)
{
    if (node == NULL) {
        return 0;
    }
    return node->height;
}

static void update_height(Accident *node)
{
    int left = height(node->left);
    int right = height(node->right);
    if (left > right) {
        node->height = 1 + left;
    } else {
        node->height = 1 + right;
    }
}

static Accident *rotate_right(Accident *node)
{
    /* Le fils gauche monte. Sa branche droite devient le fils gauche de node. */
    Accident *pivot = node->left;
    node->left = pivot->right;
    pivot->right = node;
    update_height(node);
    update_height(pivot);
    return pivot;
}

static Accident *rotate_left(Accident *node)
{
    /* Même échange dans l'autre sens : c'est le fils droit qui monte. */
    Accident *pivot = node->right;
    node->right = pivot->left;
    pivot->left = node;
    update_height(node);
    update_height(pivot);
    return pivot;
}

Accident *avl_insert(Accident *root, long long key, Accident **entry, int *inserted)
{
    if (root == NULL) {
        root = malloc(sizeof *root);
        *entry = root;
        if (root == NULL) {
            *inserted = 0;
            return NULL;
        }
        root->key = key;
        root->height = 1;
        root->left = NULL;
        root->right = NULL;
        root->vehicles = NULL;
        *inserted = 1;
        return root;
    }

    if (key == root->key) {
        /* Une autre personne du même accident doit retrouver ce même nœud. */
        *entry = root;
        *inserted = 0;
        return root;
    }
    if (key < root->key) {
        root->left = avl_insert(root->left, key, entry, inserted);
    } else {
        root->right = avl_insert(root->right, key, entry, inserted);
    }
    if (*inserted == 0) {
        return root;
    }

    /* En remontant, on corrige les branches dont les hauteurs diffèrent de deux. */
    update_height(root);
    int balance = height(root->left) - height(root->right);
    if (balance > 1) {
        /* Si la branche forme un zigzag, on redresse d'abord le fils. */
        if (height(root->left->right) > height(root->left->left)) {
            root->left = rotate_left(root->left);
        }
        return rotate_right(root);
    }
    if (balance < -1) {
        if (height(root->right->left) > height(root->right->right)) {
            root->right = rotate_right(root->right);
        }
        return rotate_left(root);
    }
    return root;
}

Accident *avl_find(Accident *root, long long key)
{
    while (root != NULL && root->key != key) {
        if (key < root->key) {
            root = root->left;
        } else {
            root = root->right;
        }
    }
    return root;
}

void avl_free(Accident *root)
{
    if (root != NULL) {
        /* Les enfants et les listes doivent être libérés avant leur parent. */
        avl_free(root->left);
        avl_free(root->right);
        free_vehicles(root->vehicles);
        free(root);
    }
}
