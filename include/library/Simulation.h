#ifndef SIMULATION_H
#define SIMULATION_H

#include "Headvar.h"

void executer_cycle(AEROPORT *Aeroport);
int verifier_ressources_disponibles(AEROPORT *Aeroport, Avions *p);
void allouer_ressources(AEROPORT *Aeroport, int id_Avions);

#endif