#include "define.h"

oxy mesureTest(char* filename);
float peakToPeak(float valeur_actuelle, float *max_prec, float *min_prec, int *etat);
int periode(float valeur_actuelle, int indmax, int *prev_indmax, int *etat, int i);
float Sp02(float acr_ptp, float acir_ptp, float dcr, float dcir);
int bpm(int periode);

	
