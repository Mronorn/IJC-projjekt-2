# Martin Petera
# xpeterm01
# FIT VUT
# 17.04. 2026
# priklad b)
# Prekladač: gcc 13.3.0

CC = gcc
CFLAGS = -std=c11 -pedantic -Wall -Wextra -g
LDFLAGS =

HTAB_OBJS = htab_init.o htab_free.o htab_clear.o htab_size.o \
            htab_bucket_count.o htab_find.o htab_lookup_add.o \
            htab_erase.o htab_for_eac.o htab_hash_function.o

.PHONY: all clean

all: tac maxwordcount maxwordcount-dynamic libhtab.a libhtab.so

check: all
	@echo "Tac test"
	@printf "a\nb\nc\n" > /tmp/tac_in.txt; \
	 printf "c\nb\na\n" > /tmp/tac_exp.txt; \
	 ./tac /tmp/tac_in.txt > /tmp/tac_out.txt; \
	 echo "  Vstup:"; cat /tmp/tac_in.txt; \
	 echo "  Výstup:"; cat /tmp/tac_out.txt; \
	 diff /tmp/tac_out.txt /tmp/tac_exp.txt

	@printf "a\nb\nc\nd\ne\n" > /tmp/tac_in.txt; \
	 printf "c\nb\na\n" > /tmp/tac_exp.txt; \
	 ./tac -l 3 /tmp/tac_in.txt > /tmp/tac_out.txt; \
	 echo "  Vstup (-l 3):"; cat /tmp/tac_in.txt; \
	 echo "  Výstup:"; cat /tmp/tac_out.txt; \
	 diff /tmp/tac_out.txt /tmp/tac_exp.txt

	@echo "Maxwordcount test"
	@echo "hello world hello" | ./maxwordcount > /tmp/mwc_out.txt; \
	 echo "  Vstup: hello world hello"; \
	 echo "  Výstup:"; cat /tmp/mwc_out.txt

	@echo "Max wordcount-dynamic test"
	@echo "hello world hello" | LD_LIBRARY_PATH=. ./maxwordcount-dynamic > /tmp/mwc_out.txt; \
	 echo "  Vstup: hello world hello"; \
	 echo "  Výstup:"; cat /tmp/mwc_out.txt

	@echo "Done"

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