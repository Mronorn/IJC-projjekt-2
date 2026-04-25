// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// priklad a)
// Prekladač: gcc 13.3.0

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024

typedef struct node {
    char *line;
    struct node *next;
} node_t;

typedef struct {
    node_t *first;
    size_t count;
} list_t;

void list_init(list_t *l) {
    l->first = NULL;
    l->count = 0;
}

void list_ins_first(list_t *l, const char *line) {
    node_t *new_one = malloc(sizeof(node_t));
    if(!new_one) {
        fprintf(stderr, "Error while alocation of memory\n");
        exit(1);
    }

    new_one->line = malloc(strlen(line) + 1);
    if(!new_one->line) {
        fprintf(stderr, "Error while aloocation memory\n");
        free(new_one);
        exit(1);
    }

    strcpy(new_one->line, line);
    new_one->next = l->first;
    l->first = new_one;
    l->count++;
}

size_t list_size(list_t *l) {
    return l->count;
}

void list_print(list_t *l) {
    for(node_t *n = l->first; n != NULL; n = n->next) {
        fputs(n->line, stdout);
    }
}

void list_free(list_t *l) {
    node_t *n = l->first;
    while(n != NULL) {
        node_t *next = n->next;
        free(n->line);
        free(n);
        n = next;
    }
    l->first = NULL;
    l->count = 0;
}

int main(int argc, char *argv[]) {
    int limit = -1;
    FILE *input = NULL;
    int argi = 1;

    if(argc > 1 && strcmp(argv[1], "-l") == 0) {
        if(argc < 3) {
            fprintf(stderr, "Error number after -l\n");
            return 1;
        }

        char *ptr;
        long val = strtol(argv[2], &ptr, 10);
        if(ptr == argv[2] || *ptr != '\0' || val < 0) {
            fprintf(stderr, "Not good number after -l\n");
            return 1;
        }
        limit = (int)val;
        argi = 3;
    }

    if(argi < argc) {
        input = fopen(argv[argi], "r");
        if(!input) {
            fprintf(stderr, "Error while openig file\n");
            return 1;
        }
    } else {
        input = stdin;
    }

    list_t l;
    list_init(&l);
    char line[MAX_LINE + 1];
    int warned = 0;
    int read_lined = 0;

    while(fgets(line, sizeof(line), input)) {
        size_t lenght = strlen(line);
        if(lenght == MAX_LINE && line[lenght - 1] != '\n') {
            if(!warned) {
                fprintf(stderr, "Line ist too long it will be shortened\n");
                warned = 1;
            }
            int c;
            while((c = fgetc(input)) != EOF && c != '\n')
                ;
        }

        list_ins_first(&l, line);
        read_lined++;
        if(limit >= 0 && read_lined >= limit) {
            break;
        }
    }

    list_print(&l);
    list_free(&l);

    if(input != stdin) {
        fclose(input);
    }

    return 0;
}