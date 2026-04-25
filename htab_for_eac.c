// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// priklad b)
// Prekladač: gcc 13.3.0

#include "htab_structure.h"

void htab_for_each(const htab_t *t, void (*f)(htab_pair_t *data)) {
    for(size_t i = 0; i < t->array_size; i++) {
        for(struct htab_item *item = t->array[i]; item != NULL; item = item->next) {
            f(&item->pair);
        }
    }
}