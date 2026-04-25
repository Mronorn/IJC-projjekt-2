// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// priklad b)
// Prekladač: gcc 13.3.0

#include "htab_structure.h"
#include <stdlib.h>
#include <string.h>

htab_pair_t *htab_lookup_add(htab_t *t, htab_key_t key) {
    size_t idx = htab_hash_function(key) % t->array_size;

    struct htab_item *item = t->array[idx];
    for(; item != NULL; item = item->next) {
        if(strcmp(item->pair.key, key) == 0) {
            item->pair.value++;
            return &item->pair;
        }
    }

    struct htab_item *new_item = malloc(sizeof(struct htab_item));
    if(new_item == NULL)
        return NULL;

    size_t key_lenghth = strlen(key) + 1;
    new_item->pair.key = malloc(key_lenghth);

    if(new_item->pair.key == NULL) {
        free(new_item);
        return NULL;
    }

    memcpy((char *)new_item->pair.key, key, key_lenghth);

    new_item->pair.value = 1;
    new_item->next = t->array[idx];
    t->array[idx] = new_item;
    t->size++;

    return &new_item->pair;
}