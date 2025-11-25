#ifndef UTILITIES_H
#define UTILITIES_H

#include "Headvar.h"

int etat_sur_banquier(AEROPORT *Aeroport, int disponible[], int max[][MAX_RESSOURCES], int allocation[][MAX_RESSOURCES], int besoin[][MAX_RESSOURCES]);
void calculer_performance(AEROPORT *Aeroport);
void liberer_ressources(AEROPORT *Aeroport, int id_Avions);
void Backup_data(AEROPORT *Aeroport);
void calculpriorite(AEROPORT *Aeroport, int id_Avions);
int tous_avions_termines(AEROPORT *Aeroport) ;

#endif