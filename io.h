// Martin Petera
// xpeterm01
// FIT VUT
// 17.04. 2026
// priklad b)
// Prekladač: gcc 13.3.0

#ifndef IO_H
#define IO_H

#include <stdio.h>

// Funkcia na čítanie slov zo vstupu
// max - maximálna dĺžka slova (vrátane '\0')
// s - buffer pre uloženie slova
// f - vstupný súbor
// Vráti počet prečítaných znakov alebo EOF pri konci súboru
int read_word(unsigned max, char *s, FILE *f);

#endif // IO_H