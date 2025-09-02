#include "affichage.h"
#include <unistd.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <windows.h>

void affichage(oxy myOxy)
{
	if( access( ".verrouData", F_OK ) != -1 ) // vérification de l'existance du fichier ".verrouData"
	{
		// Fichier existe
	}
	else{
		// Fichier n'existe pas
	
		// création du fichier ".verrouData"
		FILE* verrou;
		verrou = fopen (".verrouData", "w"); 

		// envoie du Sp02 et du bpm au document Data.txt
		FILE* data;
		data = fopen ("data.txt", "w"); // ouverture du fichier Data.txt
		if (data==NULL)
		{
			printf("fichier non existant");
		}
		fprintf(data, "%d\n", myOxy.spo2); // écriture de Sp02 dans le document Data.txt
		fprintf(data, "%d\n", myOxy.pouls); // écriture de pouls dans le document Data.txt
		fclose(data); // fermeture du fichier Data
		fclose(verrou); // fermeture du fichier verrou
		remove(".verrouData"); //suppression du fichier ".verrouData"
		Sleep(2);
	}
}

