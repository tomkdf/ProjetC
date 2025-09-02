all: projet

projet: fir.o iir.o mesure.o affichage.o fichiers.o main_sim.o autotests.o
	gcc -Wall -o projet fir.o iir.o mesure.o affichage.o fichiers.o main_sim.o autotests.o
	
autotests.o: autotests.c
	gcc -Wall -c autotests.c
	
fichiers.o: fichiers.c
	gcc -Wall -c fichiers.c
	
main_sim.o: main_sim.c
	gcc -Wall -c main_sim.c

fir.o: fir.c
	gcc -Wall -c fir.c
	
iir.o: iir.c
	gcc -Wall -c iir.c

mesure.o: mesure.c
	gcc -Wall -c mesure.c

affichage.o: affichage.c
	gcc -Wall -c affichage.c
	
clean:
	rm -rf *.o