#include "affichage.h"
#include "iir.h"
#include "fir.h"
#include "fichiers.h"
#include "autotests.h"
#include "mesure.h"

int main()
{
    int etat = 0; // État du fichier (utilisé pour la lecture)
    absorp myAbsorp, preAbsorp, Filtre; // Structures pour les signaux
    
	// Ouverture du fichier contenant les données à traiter
    FILE* myFile = initFichier("log2.dat");
	
	//Initialisation du filtre FIR

    absorp bufferFIR[51] = {0}; // Buffer circulaire pour stocker les 51 dernières valeurs
    int indexFIR = 0; // Indice de position dans le buffer FIR
	
	// Initialisation du filtre IIR
	
	preAbsorp.acr = 0.0;
	preAbsorp.dcr = 0.0;
    preAbsorp.acir = 0.0;
	preAbsorp.dcir = 0.0;
	Filtre.acr = 0.0;
	Filtre.dcr = 0.0;
    Filtre.acir = 0.0;
	Filtre.dcir = 0.0;
	
	// Initialisation des variables pour la mesure du SpO2 et du pouls
	
	float acr_max = -1000000; // Valeur max du signal ACR
	float acr_min = 1000000; // Valeur min du signal ACR
    float acir_max = -1000000; // Valeur max du signal ACIR
	float acir_min = 1000000; // Valeur min du signal ACIR
	
    int etat_acr = 0; // État du signal ACR pour détecter les crêtes
	int etat_acr_per=0; // État du signal ACR pour détecter la période
	int etat_acir = 0; // État du signal ACIR pour détecter les crêtes
	
    int indmax = 0; // Indice actuel du pic de ACR
	int prev_indmax = -1; // Indice précédent du pic de ACR
	int i = 0; // Compteur d'échantillons

	oxy myOxy; // Structure pour stocker SpO2 et BPM
	//myOxy.pouls=0;
	//myOxy.spo2=0;
	
    // Boucle principale de traitement des données
    while (etat != EOF) {
		// Lecture d'un échantillon dans le fichier
        myAbsorp = lireFichier(myFile, &etat);
		//printf("%f\n", myAbsorp.acr);
		//printf("%f\n", myAbsorp.acir);
		
        if (etat != EOF) 
		{
			// Application du filtre FIR
            myAbsorp = fir(myAbsorp, bufferFIR, &indexFIR);
			// Application du filtre IIR
            myAbsorp = iir(myAbsorp, &preAbsorp, &Filtre);
			//printf("%f\n", myAbsorp.acr);
			//printf("%f\n", myAbsorp.acir);
			
			// Calcul de la variation crête-à-crête des signaux ACR et ACIR
			float acr_ptp = peakToPeak(myAbsorp.acr, &acr_max, &acr_min, &etat_acr);
			//printf("%f\n", acr_ptp);
			float acir_ptp = peakToPeak(myAbsorp.acir, &acir_max, &acir_min, &etat_acir);
			//printf("%f\n", acir_ptp);
			
			// Calcul de la période du signal
			int per = periode(myAbsorp.acr,indmax, &prev_indmax,&etat_acr_per,i);
			
			// Calcul du taux de saturation en oxygène SpO2
			if (acr_ptp > 0 && acir_ptp > 0) {
           
				myOxy.spo2 = round(Sp02(acr_ptp, acir_ptp, myAbsorp.dcr, myAbsorp.dcir));
				printf("SpO2: %d\n", myOxy.spo2);
			}
			// Calcul de la fréquence cardiaque en battements par minute (BPM)
			if(per>0)
			{
            
				myOxy.pouls = bpm(per);
				printf("bpm: %d\n", myOxy.pouls);
			}
			i++; // Incrémentation du compteur d'échantillons
            affichage(myOxy); // Affichage des résultats (sauvegarde dans un fichier)
		}
    }
	// Fermeture du fichier après la lecture complète
    finFichier(myFile);
	
	// Exécution des tests automatiques pour vérifier la validité des filtres et des mesures
	testBlocFIR();
	testBlocIIR();
	testBlocMesure();
	testBlocAffichage();

    return EXIT_SUCCESS;
}









