// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// priklad b)
// Prekladač: gcc 13.3.0

#include "htab_structure.h"
#include <stdlib.h>

htab_t *htab_init(size_t n) {
    htab_t *t = malloc(sizeof(htab_t) + n * sizeof(struct htab_item *));
    if(t == NULL)
        return NULL;

    t->size = 0;
    t->array_size = n;
    for(size_t i = 0; i < n; i++)
        t->array[i] = NULL;

    return t;
}