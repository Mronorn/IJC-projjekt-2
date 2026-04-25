// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// priklad b)
// Prekladač: gcc 13.3.0

#include "htab_structure.h"
#include <stdlib.h>

void htab_free(htab_t *t) {
    htab_clear(t);
    free(t);
}