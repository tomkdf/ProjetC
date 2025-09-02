#include "fir.h"
#include "fichiers.h"
#include "autotests.h"
#include <stdio.h>
#include <stdlib.h>

// initialisation des valeurs de h
const double h[51] = {
        1.4774946e-019, 1.6465231e-004, 3.8503956e-004, 7.0848037e-004, 
        1.1840522e-003, 1.8598621e-003, 2.7802151e-003, 3.9828263e-003, 
        5.4962252e-003, 7.3374938e-003, 9.5104679e-003, 1.2004510e-002, 
        1.4793934e-002, 1.7838135e-002, 2.1082435e-002, 2.4459630e-002, 
        2.7892178e-002, 3.1294938e-002, 3.4578348e-002, 3.7651889e-002, 
        4.0427695e-002, 4.2824111e-002, 4.4769071e-002, 4.6203098e-002, 
        4.7081811e-002, 4.7377805e-002, 4.7081811e-002, 4.6203098e-002, 
        4.4769071e-002, 4.2824111e-002, 4.0427695e-002, 3.7651889e-002, 
        3.4578348e-002, 3.1294938e-002, 2.7892178e-002, 2.4459630e-002, 
        2.1082435e-002, 1.7838135e-002, 1.4793934e-002, 1.2004510e-002, 
        9.5104679e-003, 7.3374938e-003, 5.4962252e-003, 3.9828263e-003, 
        2.7802151e-003, 1.8598621e-003, 1.1840522e-003, 7.0848037e-004, 
        3.8503956e-004, 1.6465231e-004, 1.4774946e-019
    };

absorp firTest(char* filename) 
{
	// initialisation des variables
    absorp myAbsorp, Filtre;
    absorp buffer[51] = {0};  // Buffer circulaire initialisé à 0
    int fileState = 0;
    int index = 0;  // Indice du buffer circulaire
    FILE* pf = initFichier(filename); // ouverture de pf

    while (fileState != EOF) {
        myAbsorp = lireFichier(pf, &fileState);
        if (fileState != EOF)
		{
			// Appliquer le filtre FIR avec le buffer circulaire
			Filtre = fir(myAbsorp, buffer, &index);
			//printf("%.0f\n",Filtre.acr);
			//printf("%.0f\n",Filtre.acir);
		}
    }

    finFichier(pf); // fermeture de pf
    return Filtre;
}

absorp fir(absorp ech, absorp buffer[], int *index) {
    absorp output = {0};

    // Insérer le nouvel échantillon dans le buffer circulaire
    buffer[*index] = ech;

    // Appliquer le filtre FIR
    for (int k = 0; k <= 50; k++) {
        int bufferIndex = (*index - k + 51) % 51; // Index circulaire
        output.acr += h[k] * buffer[bufferIndex].acr; // calcul de la valeur filtré de acr
        output.acir += h[k] * buffer[bufferIndex].acir; // calcul de la valeur filtré de acir
        output.dcr += h[k] * buffer[bufferIndex].dcr; // calcul de la valeur filtré de dcr
        output.dcir += h[k] * buffer[bufferIndex].dcir; // calcul de la valeur filtré de dcir
    }

    // Mise à jour de l’index circulaire
    *index = (*index + 1) % 51;

    return output;
}