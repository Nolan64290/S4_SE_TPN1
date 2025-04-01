
pendu: pendu.o proc.o fonctions.o
	gcc pendu.o proc.o fonctions.o -o pendu
	make clean

pendu.o: pendu.c pendu.h
	gcc -c -Wall pendu.c -o pendu.o

proc.o: proc.c pendu.h
	gcc -c -Wall proc.c -o proc.o
	
fonctions.o: fonctions.c pendu.h
	gcc -c -Wall fonctions.c -o fonctions.o

clean:
	rm -f *.o


# Commandes pour compiler le programme sans makefile :
#=====================================================
#gcc -c -Wall pendu.c proc.c fonctions.c
#gcc pendu.o fonctions.o -o exe
#rm -f *.o
#./pendu
