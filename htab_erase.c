// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// priklad b)
// Prekladač: gcc 13.3.0

#include "htab_structure.h"
#include <stdlib.h>
#include <string.h>

bool htab_erase(htab_t *t, htab_key_t key) {
    size_t idx = htab_hash_function(key) % t->array_size;
    struct htab_item *previous = NULL;
    struct htab_item *item = t->array[idx];

    while(item != NULL) {
        if(strcmp(item->pair.key, key) == 0) {
            if(previous == NULL)
                t->array[idx] = item->next;
            else
                previous->next = item->next;

            free((void *)item->pair.key);
            free(item);
            t->size--;
            return true;
        }

        previous = item;
        item = item->next;
    }

    return false;
}