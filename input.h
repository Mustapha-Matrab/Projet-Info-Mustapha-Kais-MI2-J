#ifndef INPUT_H
#define INPUT_H

/* Lit un entier entre 0 et maximum. Renvoie 0 si la saisie est fermée. */
int read_choice(const char *prompt, int maximum, int *choice);

#endif
