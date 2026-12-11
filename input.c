#include "input.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int read_choice(const char *prompt, int maximum, int *choice)
{
    char line[128];

    while (1) {
        char *end;
        long value;
        printf("%s", prompt);
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL) {
            return 0;
        }

        /* Si la ligne est trop longue, on la termine avant de redemander. */
        if (strchr(line, '\n') == NULL) {
            int next = getchar();
            if (next != '\n' && next != EOF) {
                while (next != '\n' && next != EOF) {
                    next = getchar();
                }
                puts("Saisie trop longue.");
                continue;
            }
        }

        /* end permet de refuser une saisie comme « 2005abc » après avoir lu 2005. */
        errno = 0;
        value = strtol(line, &end, 10);
        if (end != line && errno != ERANGE && value >= 0 && value <= maximum) {
            while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') {
                end++;
            }
            if (*end == '\0') {
                *choice = (int)value;
                return 1;
            }
        }
        puts("Choix invalide, recommencez.");
    }
}
