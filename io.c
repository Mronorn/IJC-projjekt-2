// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// Prekladač: gcc 13.3.0

#include "io.h"
#include <ctype.h>
#include <stdio.h>

static int warned = 0;

int read_word(unsigned max, char *s, FILE *f) {
    int c;
    unsigned i = 0;

    while((c = fgetc(f)) != EOF && isspace(c))
        ;

    if(c == EOF)
        return EOF;

    do {
        if(i < max - 1) {
            s[i++] = c;
        } else {
            if(!warned) {
                fprintf(stderr, "Warning: word too long, will be truncated\n");
                warned = 1;
            }
        }
    } while((c = fgetc(f)) != EOF && !isspace(c));

    s[i] = '\0';
    return (int)i;
}