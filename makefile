
exe: pendu.o fils.o pere.o proc.o signals.o
	gcc proc.o fils.o pere.o pendu.o -o exe
	make clean

pendu.o: pendu.c pendu.h
	gcc -c -Wall pendu.c -o pendu.o

fils.o: fils.c pendu.h
	gcc -c -Wall fils.c -o fils.o

pere.o: pere.c pendu.h
	gcc -c -Wall pere.c -o pere.o

proc.o: proc.c pendu.h
	gcc -c -Wall proc.c -o proc.o
	
signals.o: signals.c pendu.h
	gcc -c -Wall signals.c -o signals.o

clean:
	rm -f *.o

# Commandes pour compiler le programme sans makefile :
#=====================================================
#gcc -c -Wall -mconsole pendu.c pere.c fils.c proc.c signals.c
#gcc -o pendu -mconsole pendu.o pere.o fils.o proc.o signals.o
#./pendu
