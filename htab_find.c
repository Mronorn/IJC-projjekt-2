#include "htab_structure.h"
#include <string.h>

htab_pair_t *htab_find(const htab_t *t, htab_key_t key){
    size_t idx = htab_hash_function(key) % t-> array_size;

    for(struct htab_item *item = t->array[idx]; item != NULL; item = item->next){
        if(strcmp(item->pair.key, key) == 0)
            return &item->pair;
    }

    return NULL;
}