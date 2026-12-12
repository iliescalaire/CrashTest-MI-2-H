# Makefile projet Crash Tech
 
CC = gcc
CFLAGS = -Wall
 
all: crashTech
 
main.o: main.c lecture.h annee.h age.h accident.h place.h
	$(CC) $(CFLAGS) -c $< -o $@
 
lecture.o: lecture.c lecture.h
	$(CC) $(CFLAGS) -c $< -o $@
 
annee.o: annee.c annee.h lecture.h
	$(CC) $(CFLAGS) -c $< -o $@
 
age.o: age.c age.h lecture.h
	$(CC) $(CFLAGS) -c $< -o $@
 
accident.o: accident.c accident.h lecture.h
	$(CC) $(CFLAGS) -c $< -o $@
 
place.o: place.c place.h lecture.h
	$(CC) $(CFLAGS) -c $< -o $@
 
crashTech: main.o lecture.o annee.o age.o accident.o place.o
	$(CC) $^ -o $@
 
clean:
	rm -f *.o crashTech
 
.PHONY: all clean
