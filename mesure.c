#include "mesure.h"
#include "fichiers.h"
#include "autotests.h"
#include "define.h"



oxy mesureTest(char* filename) {
    oxy myOxy;
    absorp myAbsorp;
    int fileState = 0;
    FILE* pf = initFichier(filename);

    // Variables pour peak-to-peak et période
    float acr_max = -1000000; // Valeur maximale pour acr, initialisée à une valeur très basse (pour trouver un maximum)
	float acr_min = 1000000; // Valeur minimale pour acr, initialisée à une valeur très haute (pour trouver un minimum)
    float acir_max = -1000000; // Valeur maximale pour acir, initialisée à une valeur très basse (pour trouver un maximum)
	float acir_min = 1000000; // Valeur minimale pour acir, initialisée à une valeur très haute (pour trouver un minimum)
	
    int etat_acr = 0; // État pour suivre l'évolution de acr
	int etat_acr_per=0; // État pour suivre la détection de la période de acr
	int etat_acir = 0; // État pour suivre l'évolution de acir
	
    int indmax = 0; // Indice du maximum actuel détecté (utilisé pour calculer la période)
	int prev_indmax = -1; // Indice du maximum précédent (utilisé pour calculer la période)
	int i =0; // Compteur pour suivre le nombre de cycles ou de lectures de données

    // Lecture des données en continu
    while (fileState != EOF) {
        myAbsorp = lireFichier(pf, &fileState); // Lecture d'une nouvelle ligne
        if (fileState == EOF) break;

        // Calcul peak-to-peak
        float acr_ptp = peakToPeak(myAbsorp.acr, &acr_max, &acr_min, &etat_acr);
        float acir_ptp = peakToPeak(myAbsorp.acir, &acir_max, &acir_min, &etat_acir);

        // Calcul période entre les max
		int per = periode(myAbsorp.acr,indmax, &prev_indmax,&etat_acr_per,i);
		
		// Si les valeurs peak-to-peak sont valides, calculer la saturation en oxygène (SpO2)
        if (acr_ptp > 0 && acir_ptp > 0) {
            myOxy.spo2 = round(Sp02(acr_ptp, acir_ptp, myAbsorp.dcr, myAbsorp.dcir));
            //printf("SpO2: %d\n", myOxy.spo2);
        }
		// Si la période est détectée, calculer le rythme cardiaque (BPM)
		if(per>0)
		{
			myOxy.pouls = bpm(per);
			//printf("bpm: %d\n", myOxy.spo2);
		}
		i++; // Incrémentation du compteur de cycles
    }

    finFichier(pf);
    return myOxy;
}


// Fonction pour calculer peak-to-peak
float peakToPeak(float valeur_actuelle, float *max_prec, float *min_prec, int *etat)
{ 

    float ptp = 0; // Initialisation de la valeur peak-to-peak
	
	// Vérification si l'on est en phase de croissance
    if (*etat == 0 && valeur_actuelle > *max_prec) {
        *max_prec = valeur_actuelle; // Mise à jour du maximum si la valeur actuelle est plus grande
		
	// Vérification si la phase de croissance est terminée	
    } else if (*etat == 0 && valeur_actuelle < *max_prec) {
        *etat = 1; // Passage à la phase de décroissance
        *min_prec = valeur_actuelle; // Définition du premier minimum
    } 
	// Vérification si l'on est en phase de décroissance
	else if (*etat == 1 && valeur_actuelle < *min_prec) {
        *min_prec = valeur_actuelle; // Mise à jour du minimum si la valeur actuelle est plus petite
    } 
	
	// Vérification si la phase de décroissance est terminée
	else if (*etat == 1 && valeur_actuelle > *min_prec) 
	{
        *etat = 0; // Retour à la phase de croissance
        ptp = *max_prec - *min_prec; //calcul du peak-to-peak
		*max_prec=valeur_actuelle;  // Réinitialisation du maximum avec la nouvelle valeur
		//printf("max: %.0f\n",*max_prec);
		//printf("min: %.0f\n",*min_prec);
	}

    
	
    return ptp;
}


// Fonction pour calculer la période
int periode(float valeur_actuelle, int indmax, int* prev_indmax, int *etat, int i) {
	int per=0; // Initialisation de la période
	
	// Détection du passage à un état positif
	if(*etat==0 && valeur_actuelle >= 0)
	{
		*etat = 1; // Marquer l'état comme détecté
		
		// Vérification si un précédent maximum a été enregistré
		if (*prev_indmax != -1) 
		{
			indmax = i; // Mettre à jour l'indice du maximum
            per = indmax - *prev_indmax; // Calcul de la période
            //printf("Période entre %d et %d: %d\n", *prev_indmax, indmax, per);
        }
        *prev_indmax = indmax; // Stocker l'indice du dernier maximum détecté
		
		
	}
	
	// Détection du passage à un état négatif
	else if(*etat==1 && valeur_actuelle <0)
	{
		*etat=0; // Réinitialisation de l'état
	}
		
    return per;
}

// Fonction pour calculer la SpO2
float Sp02(float acr_ptp, float acir_ptp, float dcr, float dcir) {
	// Calcul du rapport d'absorption du signal
    float rsir = (acr_ptp / dcr) / (acir_ptp / dcir);
	
	//printf("peak-to-peak: %.2f\n",rsir);
	float Sp02=0.0;
	
	// Approximation linéaire en fonction du rapport RsIR
	if (rsir<=1)
	{
		Sp02 =(-25*rsir+110.0);
		//printf("Sp02 = %.2f %\n", Sp02);
	}
	else
	{
		Sp02 =(-35*rsir+110.0);
		//printf("Sp02 = %.2f %\n", Sp02);
	}
    return Sp02;
}

// Fonction pour calculer la fréquence cardiaque en BPM

int bpm(int periode) {
	
	// Conversion de la période en secondes (échantillonnage de 500 Hz)
    float per = (float)periode / 500;
	
	// Calcul du BPM basé sur la période du signal cardiaque
    return round((1 / per) * 60);
}






















