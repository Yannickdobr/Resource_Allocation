#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../../include/library/Headvar.h"
#include "../../include/library/Initialisation.h"
#include "../../include/library/Simulation.h"
#include "../../include/library/Allocation_strategy.h"
#include "../../include/library/Utilities.h"



// Stratégie: Allocation Statique
void allocation_statique(AEROPORT *Aeroport) {
    printf("= ALLOCATION STATIQUE - Cycle %d =\n", Aeroport->cycle_courant);
    
    // 1) Activer les avions inactifs qui ont des demandes 
    for (int i = 0; i < Aeroport->nb_Avions; i++) {
        Avions *p = &Aeroport->Avions[i];
        if (p->etat == 0 && (p->piste_demande > 0 || p->gates_demandee > 0 || 
                            p->Pilotes_demande > 0 || p->equipe_demande > 0)) {
            p->etat = 1; // passe à prêt
            printf("Activation: %s -> PRET (Priorite: %d)\n", p->nom, p->priorite);
        }
    }

    // 2) Par ordre de priorité (1=élevé, 5=bas)
    for (int prio = 1; prio <= 5; prio++) {
        for (int i = 0; i < Aeroport->nb_Avions; i++) {
            Avions *p = &Aeroport->Avions[i];
            
            if (p->etat != 1 || p->priorite != prio) continue;//je skip les avions dont la priorité n'est pas celle demander
            
            printf("Test allocation: %s (Priorite: %d)\n", p->nom, p->priorite); //debug
            printf("  Demandes: Piste=%d, Gates=%d, Pilotes=%d, Equipe=%d\n",
                   p->piste_demande, p->gates_demandee, p->Pilotes_demande, p->equipe_demande);//debug
            printf("  Ressources libres: Piste=%d, Gates=%d, Pilotes=%d, Equipe=%d\n",
                   Aeroport->ressources[PISTE].quantite_libre, Aeroport->ressources[GATES].quantite_libre, 
                   Aeroport->ressources[PILOTES].quantite_libre, Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_libre);//debug

            // Vérifier si TOUTES les ressources demandées sont disponibles
            if (p->piste_demande <= Aeroport->ressources[PISTE].quantite_libre && p->gates_demandee <= Aeroport->ressources[GATES].quantite_libre &&
                p->Pilotes_demande <= Aeroport->ressources[PILOTES].quantite_libre &&  p->equipe_demande <= Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_libre) {
                
                printf(" = RESSOURCES DISPONIBLES =\n");
                
                // Allouer les ressources
                allouer_ressources(Aeroport, i);

                p->cycles_attente = 0;
                
                printf("  SUCCES: %s en EXECUTION pour %d cycles\n", p->nom, p->duree_execution);
                printf("  Nouvelles allocations: P%d G%d Pl%d E%d\n",
                       p->piste_alloue, p->gates_allouee, p->Pilotes_alloue, p->equipe_alloue);
                printf("= ALLOCATION REUSSIE =\n\n");
                return; // Un seul avion par cycle
                
            } else {
                
                printf("  ECHEC: Ressources insuffisantes\n");
                p->cycles_attente++;
                Aeroport->total_allocations_echouees++;
                
                // Afficher les ressources manquantes
                if (p->piste_demande > Aeroport->ressources[PISTE].quantite_libre)
                    printf("     Manque %d piste(s)\n", p->piste_demande - Aeroport->ressources[PISTE].quantite_libre);
                if (p->gates_demandee > Aeroport->ressources[GATES].quantite_libre)
                    printf("     Manque %d gate(s)\n", p->gates_demandee - Aeroport->ressources[GATES].quantite_libre);
                if (p->Pilotes_demande > Aeroport->ressources[PILOTES].quantite_libre)
                    printf("     Manque %d pilote(s)\n", p->Pilotes_demande - Aeroport->ressources[PILOTES].quantite_libre);
                if (p->equipe_demande > Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_libre)
                    printf("     Manque %d equipe(s)\n", p->equipe_demande - Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_libre);
            }
        }
    }
    
    printf("= AUCUNE ALLOCATION POSSIBLE CE CYCLE =\n\n");
}



// Stratégie: Équitable
void allocation_dynamique_Algorithme_du_Banquier(AEROPORT *Aeroport) { 
    printf("= ALGORITHME DU BANQUIER - Cycle %d =\n", Aeroport->cycle_courant);

    // 1) Activer les avions inactifs
    for (int i = 0; i < Aeroport->nb_Avions; i++) {
        Avions *p = &Aeroport->Avions[i];
        if (p->etat == 0) {
            p->etat = 1;
            printf("Activation: %s -> PRET\n", p->nom);
        }
    }

    //Matrices necessaires pour l'algorithme du banquier
    int disponible[MAX_RESSOURCES];
    int max[Aeroport->nb_Avions][MAX_RESSOURCES];
    int allocation[Aeroport->nb_Avions][MAX_RESSOURCES];
    int besoin[Aeroport->nb_Avions][MAX_RESSOURCES];
    
    // Initialiser les ressources disponibles
    disponible[PISTE] = Aeroport->ressources[PISTE].quantite_libre;
    disponible[GATES] = Aeroport->ressources[GATES].quantite_libre;
    disponible[PILOTES] = Aeroport->ressources[PILOTES].quantite_libre;
    disponible[EQUIPE_MAINTENANCE] = Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_libre;
    
    // Initialiser les matrices
    for (int i = 0; i < Aeroport->nb_Avions; i++) {
        Avions *p = &Aeroport->Avions[i];
        
        // Matrice MAX
        max[i][PISTE] = p->piste_max;
        max[i][GATES] = p->gates_max;
        max[i][PILOTES] = p->Pilotes_max;
        max[i][EQUIPE_MAINTENANCE] = p->equipe_max;
        
        // Matrice Allocation
        allocation[i][PISTE] = p->piste_alloue;
        allocation[i][GATES] = p->gates_allouee;
        allocation[i][PILOTES] = p->Pilotes_alloue;
        allocation[i][EQUIPE_MAINTENANCE] = p->equipe_alloue;
        
        // Matrice Besoin = MAX - Allocation
        besoin[i][PISTE] = max[i][PISTE] - allocation[i][PISTE];
        besoin[i][GATES] = max[i][GATES] - allocation[i][GATES];
        besoin[i][PILOTES] = max[i][PILOTES] - allocation[i][PILOTES];
        besoin[i][EQUIPE_MAINTENANCE] = max[i][EQUIPE_MAINTENANCE] - allocation[i][EQUIPE_MAINTENANCE];
        
        printf("Avion %d (%s):\n", i, p->nom);//debug
        printf("  MAX: P%d G%d Pl%d E%d\n", max[i][PISTE], max[i][GATES], max[i][PILOTES], max[i][EQUIPE_MAINTENANCE]);//debug
        printf("  Allocation: P%d G%d Pl%d E%d\n", allocation[i][PISTE], allocation[i][GATES], allocation[i][PILOTES], allocation[i][EQUIPE_MAINTENANCE]);//debug
        printf("  Besoin: P%d G%d Pl%d E%d\n", besoin[i][PISTE], besoin[i][GATES], besoin[i][PILOTES], besoin[i][EQUIPE_MAINTENANCE]);//debug
        printf("  Demande: P%d G%d Pl%d E%d\n", p->piste_demande, p->gates_demandee, p->Pilotes_demande, p->equipe_demande);//debug
    }
    
    printf("Disponible: P%d G%d Pl%d E%d\n", disponible[PISTE], disponible[GATES], disponible[PILOTES], disponible[EQUIPE_MAINTENANCE]);//debug

    //Essayer d'allouer chaque avion prêt
    for (int i = 0; i < Aeroport->nb_Avions; i++) {
        Avions *p = &Aeroport->Avions[i];
        
         
        if (p->etat != 1) continue;
        
        printf("\n--- Test allocation pour: %s ---\n", p->nom);

        // Vérifier si la demande ≤ besoin
        if (p->piste_demande > besoin[i][PISTE] ||
            p->gates_demandee > besoin[i][GATES] ||
            p->Pilotes_demande > besoin[i][PILOTES] ||
            p->equipe_demande > besoin[i][EQUIPE_MAINTENANCE]) {
            printf("  REFUSER: Demande depasse le besoin\n");
            Aeroport->total_allocations_echouees++;
            p->cycles_attente++;
            continue;
        }

        //verifier si la demande est nulle 
        if (p->piste_demande == 0 && p->gates_demandee == 0 && p->Pilotes_demande == 0 && p->equipe_demande == 0) {
            printf("  Cet avion ne demande rien on le saute et il passe à l'état terminer\n");
            liberer_ressources(Aeroport,i);
            continue;
        }


        // Vérifier si ressources disponibles pour la demande
        if (p->piste_demande > disponible[PISTE] ||
            p->gates_demandee > disponible[GATES] ||
            p->Pilotes_demande > disponible[PILOTES] ||
            p->equipe_demande > disponible[EQUIPE_MAINTENANCE]) {
            printf("  REFUSER: Ressources insuffisantes\n");
            Aeroport->total_allocations_echouees++;
            p->cycles_attente++;
            continue;
        }

        printf("  Ressources disponibles, test de securite...\n");

        // SIMULATION de l'allocation
        int dispo_simul[MAX_RESSOURCES];
        int max_simul[Aeroport->nb_Avions][MAX_RESSOURCES];
        int alloc_simul[Aeroport->nb_Avions][MAX_RESSOURCES];
        int besoin_simul[Aeroport->nb_Avions][MAX_RESSOURCES];
        
        // Copier l'état actuel
        for (int r = 0; r < MAX_RESSOURCES; r++) {
            dispo_simul[r] = disponible[r];
        }
        for (int j = 0; j < Aeroport->nb_Avions; j++) {
            for (int r = 0; r < MAX_RESSOURCES; r++) {
                max_simul[j][r] = max[j][r];
                alloc_simul[j][r] = allocation[j][r];
                besoin_simul[j][r] = besoin[j][r];
            }
        }
        
        // Simuler l'allocation pour l'avion i
        dispo_simul[PISTE] -= p->piste_demande;
        dispo_simul[GATES] -= p->gates_demandee;
        dispo_simul[PILOTES] -= p->Pilotes_demande;
        dispo_simul[EQUIPE_MAINTENANCE] -= p->equipe_demande;
        
        alloc_simul[i][PISTE] += p->piste_demande;
        alloc_simul[i][GATES] += p->gates_demandee;
        alloc_simul[i][PILOTES] += p->Pilotes_demande;
        alloc_simul[i][EQUIPE_MAINTENANCE] += p->equipe_demande;
        
        besoin_simul[i][PISTE] -= p->piste_demande;
        besoin_simul[i][GATES] -= p->gates_demandee;
        besoin_simul[i][PILOTES] -= p->Pilotes_demande;
        besoin_simul[i][EQUIPE_MAINTENANCE] -= p->equipe_demande;

        // TEST DE SÉCURITÉ
        int etat_sur = etat_sur_banquier(Aeroport, dispo_simul, max_simul, alloc_simul, besoin_simul);

        if (etat_sur) {
            printf("  -> ETAT SUR: Allocation reelle pour %s\n", p->nom);
            
            // Allocation RÉELLE
            allouer_ressources(Aeroport, i);
            p->etat = 2;
            p->cycles_attente = 0;
            
            printf("=== ALLOCATION REUSSIE ===\n\n");
            return;
        } else {
            printf("  -> ETAT NON SUR: Allocation refusee pour %s\n", p->nom);
            p->cycles_attente++;
            Aeroport->total_allocations_echouees++;
        }
    }

    printf("=== AUCUNE ALLOCATION POSSIBLE CE CYCLE ===\n\n");
}

// Stratégie: Allocation Dynamique (Équitable avec priorité)
void allocation_optimale(AEROPORT *Aeroport) {
    printf("=== ALLOCATION DYNAMIQUE - Cycle %d ===\n", Aeroport->cycle_courant);

    // 1) Activer les avions inactifs
    for (int i = 0; i < Aeroport->nb_Avions; i++) {
        Avions *p = &Aeroport->Avions[i];
        if (p->etat == 0) {
            p->etat = 1; // passe à prêt
            printf("Activation: %s -> PRET (Priorite: %d, Attente: %d cycles)\n", 
                   p->nom, p->priorite, p->cycles_attente);
        }
    }

    // 2) Calculer un score pour chaque avion prêt (priorité + temps d'attente)
    int scores[Aeroport->nb_Avions];
    int max_score = 0;
    
    for (int i = 0; i < Aeroport->nb_Avions; i++) {
        Avions *p = &Aeroport->Avions[i];
        scores[i] = 0;
        
        if (p->etat == 1) {
            // Base: priorité (5=élevé 5 points, 1=bas 1 point)
            scores[i] += p->priorite * 10;
            
            // Bonus pour temps d'attente (évite la famine)
            scores[i] += p->cycles_attente * 2;
            
            // Bonus si demande partielle peut être satisfaite
            int ressources_satisfaites = 0;
            if (p->piste_demande <= Aeroport->ressources[PISTE].quantite_libre && p->piste_demande > 0) 
                ressources_satisfaites++;
            if (p->gates_demandee <= Aeroport->ressources[GATES].quantite_libre && p->gates_demandee > 0) 
                ressources_satisfaites++;
            if (p->Pilotes_demande <= Aeroport->ressources[PILOTES].quantite_libre && p->Pilotes_demande > 0) 
                ressources_satisfaites++;
            if (p->equipe_demande <= Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_libre && p->equipe_demande > 0) 
                ressources_satisfaites++;
            
            scores[i] += ressources_satisfaites * 5;
            
            if (scores[i] > max_score) max_score = scores[i];
            
            printf("  %s: Score=%d (Priorite=%d, Attente=%d, Ressources=%d)\n",
                   p->nom, scores[i], p->priorite, p->cycles_attente, ressources_satisfaites);
        }
    }

    // 3) Essayer d'allouer par ordre de score décroissant
    for (int score = max_score; score >= 0; score--) {
        for (int i = 0; i < Aeroport->nb_Avions; i++) {
            Avions *p = &Aeroport->Avions[i];
            
            if (p->etat != 1 || scores[i] != score) continue;
            
            printf("Test allocation: %s (Score: %d)\n", p->nom, score);
            printf("  Demandes: Piste=%d, Gates=%d, Pilotes=%d, Equipe=%d\n",
                   p->piste_demande, p->gates_demandee, p->Pilotes_demande, p->equipe_demande);

            // Vérifier si TOUTES les ressources demandées sont disponibles
            if (p->piste_demande <= Aeroport->ressources[PISTE].quantite_libre &&
                p->gates_demandee <= Aeroport->ressources[GATES].quantite_libre &&
                p->Pilotes_demande <= Aeroport->ressources[PILOTES].quantite_libre &&
                p->equipe_demande <= Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_libre) {
                
                printf("  -> RESSOURCES DISPONIBLES\n");
                allouer_ressources(Aeroport,i);
                p->cycles_attente = 0;
                
                printf("  -> SUCCES: %s en EXECUTION pour %d cycles\n", p->nom, p->duree_execution);
                printf("  Nouvelles allocations: P%d G%d Pl%d E%d\n",
                       p->piste_alloue, p->gates_allouee, p->Pilotes_alloue, p->equipe_alloue);
                printf("=== ALLOCATION REUSSIE ===\n\n");
                return;
                
            } else {
                printf("  -> ECHEC: Ressources insuffisantes\n");
                p->cycles_attente++;
                Aeroport->total_allocations_echouees++;
            }
        }
    }
    
    printf("=== AUCUNE ALLOCATION POSSIBLE CE CYCLE ===\n\n");
}
