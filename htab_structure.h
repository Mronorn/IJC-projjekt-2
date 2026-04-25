// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// priklad b)
// Prekladač: gcc 13.3.0

#ifndef HTAB_STRUCTURE_H
#define HTAB_STRUCTURE_H

#include "htab.h"

struct htab_item {
    htab_pair_t pair;
    struct htab_item *next;
};

struct htab {
    size_t size;
    size_t array_size;
    struct htab_item *array[];
};

#endif