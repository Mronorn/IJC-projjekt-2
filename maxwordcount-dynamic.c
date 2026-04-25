// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// priklad b)
// Prekladač: gcc 13.3.0

#include "htab.h"
#include "io.h"
#include <stdio.h>
#include <stdlib.h>

#define MAX_WORD_LEN 256

unsigned global_max = 0;

void find_max(htab_pair_t *pair) {
    if(pair->value > global_max) {
        global_max = pair->value;
    }
}

void print_max(htab_pair_t *pair) {
    if(pair->value == global_max) {
        printf("%s\t%u\n", pair->key, pair->value);
    }
}

int main() {
    htab_t *tab = htab_init(1024);
    if(tab == NULL) {
        fprintf(stderr, "Failed to allocate hash table\n");
        return 1;
    }

    char word[MAX_WORD_LEN];
    while(read_word(MAX_WORD_LEN, word, stdin) != EOF) {
        if(htab_lookup_add(tab, word) == NULL) {
            fprintf(stderr, "Failed to insert word\n");
            break;
        }
    }

    htab_for_each(tab, find_max);

    htab_for_each(tab, print_max);

    htab_free(tab);
    return 0;
}