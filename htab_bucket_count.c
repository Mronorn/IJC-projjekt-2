// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// priklad b)
// Prekladač: gcc 13.3.0

#include "htab_structure.h"

size_t htab_bucket_count(const htab_t *t) {
    return t->array_size;
}