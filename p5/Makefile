hash: hash.o sha256.o sha256constants.o
	gcc hash.o sha256.o sha256constants.o -o hash
hash.o: hash.c sha256.h sha256constants.h
	gcc -Wall -std=c99 -g -c -o hash.o hash.c
sha256.o: sha256.c sha256.h sha256constants.h
	gcc -Wall -std=c99 -g -c -o sha256.o sha256.c
sha256test.o: sha256test.c sha256.h sha256constants.h
	gcc -Wall -std=c99 -g -c -o sha256test.o sha256test.c
sha256constants.o: sha256constants.c sha256constants.h
	gcc -Wall -std=c99 -g -c -o sha256constants.o sha256constants.c
sha256test: sha256test.o sha256.o sha256constants.o
	gcc sha256test.o sha256.o sha256constants.o -o sha256test
clean: 
	-rm -f sha256test
	-rm -f hash
	-rm -f *.o