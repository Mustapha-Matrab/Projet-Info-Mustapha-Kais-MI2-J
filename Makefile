CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2

crashTech: main.o csv.o year_data.o age_data.o
	$(CC) $(CFLAGS) -o $@ $^

main.o: main.c csv.h year_data.h age_data.h
csv.o: csv.c csv.h
year_data.o: year_data.c year_data.h csv.h
age_data.o: age_data.c age_data.h csv.h

clean:
	rm -f crashTech main.o csv.o year_data.o age_data.o

.PHONY: clean
