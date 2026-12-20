run: initialiser
	./initialiser

initialiser: initialiser.c
	gcc -Wall -o initialiser initialiser.c

clean:
	rm -f initialiser
