#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../../include/library/Headvar.h"
#include "../../include/library/Initialisation.h"
#include "../../include/library/Simulation.h"
#include "../../include/library/Allocation_strategy.h"
#include "../../include/library/Utilities.h"

void allocation_initiale(AEROPORT *Aeroport, int indice){

    if (indice < 0 || indice >= Aeroport->nb_Avions) return;
    
    Avions *p = &Aeroport->Avions[indice];
    
    // Allouer les ressources
    Aeroport->ressources[PISTE].quantite_utilisee += p->piste_alloue;
    Aeroport->ressources[PISTE].quantite_libre -= p->piste_alloue;
    
    Aeroport->ressources[GATES].quantite_utilisee += p->gates_allouee;
    Aeroport->ressources[GATES].quantite_libre -= p->gates_allouee;
    
    Aeroport->ressources[PILOTES].quantite_utilisee += p->Pilotes_alloue;
    Aeroport->ressources[PILOTES].quantite_libre -= p->Pilotes_alloue;
    
    Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_utilisee += p->equipe_alloue;
    Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_libre -= p->equipe_alloue;
    
    
     for (int i = 0; i < Aeroport->nb_ressources; i++) {
        Aeroport->ressources[i].utilisation = ((float)Aeroport->ressources[i].quantite_utilisee / 
                                        Aeroport->ressources[i].quantite_totale) * 100.0;
    }

}

void initialiser_Aeroport(AEROPORT *Aeroport) {
    Aeroport->nb_Avions = 0;
    Aeroport->nb_ressources = 0;
    Aeroport->cycle_courant = 0;
    Aeroport->performance_totale = 0.0;

    Aeroport->total_allocations_reussies = 0;
    Aeroport->total_allocations_echouees = 0;
    Aeroport->cycles_attente_total = 0;
    Aeroport->avions_termines = 0;
    Aeroport->taux_utilisation_moyen = 0.0;
    Aeroport->interblocages_detectes = 0;
    
    
    initialiser_ressources(Aeroport);
    initialiser_Avions(Aeroport);
    for (int i = 0; i < Aeroport->nb_Avions; i++) {
        allocation_initiale(Aeroport,i) ;
        calculpriorite(Aeroport, i) ;
    }
    backup_data(Aeroport);

}

void initialiser_ressources(AEROPORT *Aeroport) {
    // PISTES
    RessourceSysteme r1 = {PISTE, "Pistes de decollage", "piste(s)", Pi, 0, Pi, 0.0};
    // GATES
    RessourceSysteme r2 = {GATES, "Gates", "Porte(s)", G, 0, G, 0.0};
    // PILOTES
    RessourceSysteme r3 = {PILOTES, "Pilotes", "pilotes", Plt, 0, Plt, 0.0};
    // EQUIPE DE MAINTENANCE
    RessourceSysteme r4 = {EQUIPE_MAINTENANCE, "Equipe de maintenance", "equipe(s)", E, 0, E, 0.0};
    
    Aeroport->ressources[Aeroport->nb_ressources++] = r1;
    Aeroport->ressources[Aeroport->nb_ressources++] = r2;
    Aeroport->ressources[Aeroport->nb_ressources++] = r3;
    Aeroport->ressources[Aeroport->nb_ressources++] = r4;

}

void initialiser_Avions(AEROPORT *Aeroport) {
    // Avions 1 
    Avions a1 = {
        1001, "Emirates airline", 1, 0, 0.0, 8, 8, 0,
        1, 0, 1, 0,    // Demandes
        0, 1, 1, 0,    // Allouer
        1, 1, 2, 4     //ressources max (nécessaire pour l'atterisage ou au décollage)
    };
    
    // Avions 2
    Avions a2 = {
        1002, "AirFrance", 2, 0, 0.0, 12, 12, 0,
        0, 0, 0, 2,    // Demandes
        1, 0, 2, 0,     // Allouer
        1, 1, 2, 2    //ressources max (nécessaire pour l'atterisage ou au décollage)
    };
    
    // Avions 3
    Avions a3 = {
        1003, "CAMERCO", 3, 0, 0.0, 10, 10, 0,
        1, 1, 2, 0,    // Demandes
        0, 0, 0, 2,     // Allouer
        1, 1, 2, 2     //ressources max (nécessaire pour l'atterisage ou au décollage)
    };
    
    // Avions 4
    Avions a4 = {
        1004, "Brudges Airline", 4, 0, 0.0, 6, 6, 0,
        1, 0, 2, 0,    // Demandes
        0, 1, 0, 2,     // Allouer
        1, 1, 2, 2     //ressources max (nécessaire pour l'atterisage ou au décollage)
    };
    
    Aeroport->Avions[Aeroport->nb_Avions++] = a1;
    Aeroport->Avions[Aeroport->nb_Avions++] = a2;
    Aeroport->Avions[Aeroport->nb_Avions++] = a3;
    Aeroport->Avions[Aeroport->nb_Avions++] = a4;
}
