CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2

OBJECTS = main.o csv.o year_data.o age_data.o crash_data.o avl.o crash_lists.o input.o

crashTech: $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

main.o: main.c csv.h year_data.h age_data.h crash_data.h
csv.o: csv.c csv.h
year_data.o: year_data.c year_data.h csv.h avl.h input.h
age_data.o: age_data.c age_data.h csv.h input.h
crash_data.o: crash_data.c crash_data.h avl.h crash_lists.h csv.h input.h
avl.o: avl.c avl.h crash_lists.h csv.h
crash_lists.o: crash_lists.c crash_lists.h csv.h
input.o: input.c input.h

clean:
	rm -f crashTech $(OBJECTS)

.PHONY: clean
