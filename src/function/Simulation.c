#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../../include/library/Headvar.h"
#include "../../include/library/Initialisation.h"
#include "../../include/library/Simulation.h"
#include "../../include/library/Allocation_strategy.h"
#include "../../include/library/Utilities.h"

void executer_cycle(AEROPORT *Aeroport) {
    if (tous_avions_termines(Aeroport)) {
        printf("=== SIMULATION TERMINÉE ===\n");
        return;
    }

    Aeroport->cycle_courant++;
    
    // Mettre à jour la progression des Avions en cours
    for (int i = 0; i < Aeroport->nb_Avions; i++) {
        Avions *p = &Aeroport->Avions[i];
        
        if (p->etat == 2) { // En cours d'exécution
            p->unite_de_temps_restants--;
            p->progression = ((float)(p->duree_execution - p->unite_de_temps_restants) / p->duree_execution) * 100.0;
            
            if (p->unite_de_temps_restants <= 0) {
                liberer_ressources(Aeroport, i);
                p->progression = 100.0;
            }
        }

        if (p->etat == 1) { // Avion en attente
            Aeroport->cycles_attente_total++;
        }
        printf("%s: ETAT=%d, RESTANT=%d, DUREE=%d\n", 
       p->nom, p->etat, p->unite_de_temps_restants, p->duree_execution);
    }
    
    // Mettre à jour les pourcentages d'utilisation des ressources
    float somme_utilisation = 0.0;
    for (int i = 0; i < Aeroport->nb_ressources; i++) {
        Aeroport->ressources[i].utilisation = ((float)Aeroport->ressources[i].quantite_utilisee / 
                                        Aeroport->ressources[i].quantite_totale) * 100.0;
        somme_utilisation += Aeroport->ressources[i].utilisation;
    }

    Aeroport->taux_utilisation_moyen = somme_utilisation / Aeroport->nb_ressources;

}

int verifier_ressources_disponibles(AEROPORT *Aeroport, Avions *p) {
    return (p->piste_demande <= Aeroport->ressources[PISTE].quantite_libre &&
            p->gates_demandee <= Aeroport->ressources[GATES].quantite_libre &&
            p->Pilotes_demande <= Aeroport->ressources[PILOTES].quantite_libre &&
            p->equipe_demande <= Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_libre);
}

void allouer_ressources(AEROPORT *Aeroport, int id_Avions) {
    if (id_Avions < 0 || id_Avions >= Aeroport->nb_Avions) return;
    
    Avions *p = &Aeroport->Avions[id_Avions];
    
    // Allouer les ressources                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        
    Aeroport->ressources[PISTE].quantite_utilisee += p->piste_demande;
    Aeroport->ressources[PISTE].quantite_libre -= p->piste_demande;
    
    Aeroport->ressources[GATES].quantite_utilisee += p->gates_demandee;
    Aeroport->ressources[GATES].quantite_libre -= p->gates_demandee;
    
    Aeroport->ressources[PILOTES].quantite_utilisee += p->Pilotes_demande;
    Aeroport->ressources[PILOTES].quantite_libre -= p->Pilotes_demande;
    
    Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_utilisee += p->equipe_demande;
    Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_libre -= p->equipe_demande;
    
    // Mettre à jour les allocations du Avions
    if(p->piste_demande == 0) {
        p->piste_alloue = 0;
    }else{
        p->piste_alloue += p->piste_demande;
    }
    
    if (p->gates_demandee == 0){
        p->gates_allouee = 0;
    }else{
        p->gates_allouee += p->gates_demandee;
    }

    if (p->Pilotes_demande = 0){
        p->piste_alloue = 0;
    }else{
        p->Pilotes_alloue += p->Pilotes_demande; 
    }

    if (p->equipe_demande == 0){
        p->piste_alloue = 0;
    }else{
        p->equipe_alloue += p->equipe_demande;
    }

    p->etat = 2; // En cours d'exécution
    Aeroport->total_allocations_reussies++;
}
