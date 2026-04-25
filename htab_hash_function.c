// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// priklad b)
// Prekladač: gcc 13.3.0

#include "htab_structure.h"
#include <stdint.h>

size_t htab_hash_function(htab_key_t string) {
    uint32_t h = 0;
    const unsigned char *p;
    for(p = (const unsigned char *)string; *p != '\0'; p++)
        h = 65599 * h + *p;
    return h;
}