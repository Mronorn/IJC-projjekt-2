#include "htab_structure.h"

size_t htab_bucket_count(const htab_t *t){
    return t->array_size;
}