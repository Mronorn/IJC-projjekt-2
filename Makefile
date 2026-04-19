CC = gcc
CFLAGS = -std=c11 -pedantic -Wall -Wextra -g
LDFLAGS =

HTAB_OBJS = htab_init.o htab_free.o htab_clear.o htab_size.o \
            htab_bucket_count.o htab_find.o htab_lookup_add.o \
            htab_erase.o htab_for_eac.o htab_hash_function.o

.PHONY: all clean

all: tac maxwordcount maxwordcount-dynamic libhtab.a libhtab.so

tac: tac.o
	$(CC) $(CFLAGS) -o $@ $^

libhtab.a: $(HTAB_OBJS)
	ar rcs $@ $^

libhtab.so: $(HTAB_OBJS)
	$(CC) -shared -fPIC -o $@ $^

maxwordcount: maxwordcount.o io.o libhtab.a
	$(CC) $(CFLAGS) -o $@ $^ -L. -lhtab

maxwordcount-dynamic: maxwordcount-dynamic.o io.o
	$(CC) $(CFLAGS) -o $@ $^ -L. -lhtab

zip:
	zip xpeterm01.zip *.c *.h Makefile

clean:
	rm -f *.o tac maxwordcount maxwordcount-dynamic libhtab.a libhtab.so