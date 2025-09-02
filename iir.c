#include "iir.h"
#include "fichiers.h"
#include "autotests.h"

const float alpha = 0.992;

absorp iirTest(char* filename)
{
	absorp	myAbsorp, preAbsorp, Filtre;
	
	// initialisation des variables
	int fileState = 0;
	FILE* pf=initFichier(filename); // ouverture du fichier pf
	
	// Initialisation des valeurs précédentes (avant filtrage)
	preAbsorp.acr = 0.0;
	preAbsorp.dcr = 0.0;
    preAbsorp.acir = 0.0;
	preAbsorp.dcir = 0.0;
	
	// Initialisation des valeurs après filtrage
	Filtre.acr = 0.0;
	Filtre.dcr = 0.0;
    Filtre.acir = 0.0;
	Filtre.dcir = 0.0;
	
	if (pf == NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        return myAbsorp;
    }
	else{
		while(fileState != EOF)
		{
			myAbsorp = lireFichier(pf,&fileState); // lecture du fichier pf
			if (fileState == EOF) break;
			Filtre = iir(myAbsorp,&preAbsorp,&Filtre); 
			//printf("%.0f\n",Filtre.acr);
			//printf("%.0f\n",Filtre.acir);
		}
		finFichier(pf); // fermeture du fichier pf
		return Filtre;
	}
	
}
absorp iir(absorp myAbsorp, absorp* preAbsorp, absorp* Filtre)
{
	Filtre->acr = myAbsorp.acr - preAbsorp->acr + alpha*Filtre->acr; // Filtrage de acr
	Filtre->acir = myAbsorp.acir - preAbsorp->acir + alpha*Filtre->acir; // Filtrage de acir
	Filtre->dcr = myAbsorp.dcr; // Valeur dcr inchangé
	Filtre->dcir = myAbsorp.dcir; // Valeur dcir inchangé
	// Mise à jour des valeurs précédentes pour le prochain appel du filtre
	preAbsorp->acr = myAbsorp.acr; // actualisation de la valeur i-1 de acr
	preAbsorp->acir = myAbsorp.acir; // actualisation de la valeur i-1 de acir
	
	return *Filtre;
}
	
	

