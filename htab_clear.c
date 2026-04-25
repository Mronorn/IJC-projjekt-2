// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// priklad b)
// Prekladač: gcc 13.3.0

#include "htab_structure.h"
#include <stdlib.h>

void htab_clear(htab_t *t) {
    for(size_t i = 0; i < t->array_size; i++) {
        struct htab_item *item = t->array[i];
        while(item != NULL) {
            struct htab_item *next = item->next;
            free((void *)item->pair.key);
            free(item);
            item = next;
        }

        t->array[i] = NULL;
    }
    t->size = 0;
}