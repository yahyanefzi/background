CC = gcc
CFLAGS = -Wall -Wextra -O2
LDFLAGS = -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

all: game

game: main.o fonctions_jeu.o fonctions_scores.o
	$(CC) -o game main.o fonctions_jeu.o fonctions_scores.o $(LDFLAGS)

main.o: main.c main.h
	$(CC) $(CFLAGS) -c main.c

fonctions_jeu.o: fonctions_jeu.c main.h
	$(CC) $(CFLAGS) -c fonctions_jeu.c

fonctions_scores.o: fonctions_scores.c main.h
	$(CC) $(CFLAGS) -c fonctions_scores.c

clean:
	rm -f *.o game

run: game
	./game
