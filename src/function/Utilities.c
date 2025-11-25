#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../../include/library/Headvar.h"
#include "../../include/library/Initialisation.h"
#include "../../include/library/Simulation.h"
#include "../../include/library/Allocation_strategy.h"
#include "../../include/library/Utilities.h"

//sauvegarde des données 
void backup_data(AEROPORT *Aeroport){
    for (int i = 0; i < Aeroport->nb_Avions; i++){
        Avions *a = &Aeroport->Avions[i];
        Avions *s = &Aeroport->Save_Avions[i];
        s->piste_alloue = a->piste_alloue;
        s->piste_demande = a->piste_demande;
        s->Pilotes_alloue = a->Pilotes_alloue;
        s->Pilotes_demande = a->Pilotes_demande;
        s->equipe_alloue = a->equipe_alloue;
        s->equipe_demande = a->equipe_demande;
        s->gates_allouee = a->gates_allouee;
        s->gates_demandee = a->gates_demandee;

    }
}


// Fonction pour vérifier si le système est dans un état sûr
int etat_sur_banquier(AEROPORT *Aeroport, int disponible[], int max[][MAX_RESSOURCES], int allocation[][MAX_RESSOURCES], int besoin[][MAX_RESSOURCES]) {
    int travail[MAX_RESSOURCES];
    int termine[Aeroport->nb_Avions];
    int i, j;

    // Initialisation
    for (i = 0; i < Aeroport->nb_Avions; i++) {
        termine[i] = 0;
    }
    for (i = 0; i < MAX_RESSOURCES; i++) {
        travail[i] = disponible[i];
    }

    // Trouver une séquence sûre
    int progression;
    do {
        progression = 0;
        for (i = 0; i < Aeroport->nb_Avions; i++) {
            if (!termine[i] && Aeroport->Avions[i].etat != 3) {
                // Vérifier si le besoin ≤ travail pour toutes les ressources
                int peut_allouer = 1;
                for (j = 0; j < MAX_RESSOURCES; j++) {
                    if (besoin[i][j] > travail[j]) {
                        peut_allouer = 0;
                        break;
                    }
                }

                // Si le processus peut être alloué, libérer ses ressources
                if (peut_allouer) {
                    for (j = 0; j < MAX_RESSOURCES; j++) {
                        travail[j] += allocation[i][j];
                    }
                    termine[i] = 1;
                    progression = 1;
                    i = -1; // Redémarrer depuis le début
                    break;
                }
            }
        }
    } while (progression);

    // Vérifier si tous les processus peuvent terminer
    for (i = 0; i < Aeroport->nb_Avions; i++) {
        if (!termine[i] && Aeroport->Avions[i].etat != 3) {
            return 0; // État non sûr
        }
    }
    return 1; // État sûr
}

void liberer_ressources(AEROPORT *Aeroport, int id_Avions) {
    if (id_Avions < 0 || id_Avions >= Aeroport->nb_Avions) return;
    
    Avions *p = &Aeroport->Avions[id_Avions];
    Avions *a = &Aeroport->Save_Avions[id_Avions];
    
    printf(" LIBERATION COMPLETE pour %s\n", p->nom);
    
    // Calculer ce qui DOIT être libéré basé sur les données sauvegarder 
    if (a->piste_alloue != 0 ){//test pour savoir si l'avion attéris ou décolle 

        int piste_a_liberer = a->piste_alloue + a->piste_demande;
        int gates_a_liberer = a->gates_allouee + a->gates_demandee; 
        int Pilotes_a_liberer = a->Pilotes_alloue + a->Pilotes_demande;
        int equipe_a_liberer = a->equipe_alloue + a->equipe_demande;
    
        printf("  A liberer: P%d G%d Pi%d E%d (MAX de l'avion)\n",
           piste_a_liberer, gates_a_liberer, Pilotes_a_liberer,equipe_a_liberer);
    
        // Libérer TOUTES les ressources (basé sur le MAX)
        Aeroport->ressources[PISTE].quantite_utilisee -= piste_a_liberer;
        Aeroport->ressources[PISTE].quantite_libre += piste_a_liberer;
    
        Aeroport->ressources[GATES].quantite_utilisee -= gates_a_liberer;
        Aeroport->ressources[GATES].quantite_libre += gates_a_liberer;
    
        Aeroport->ressources[PILOTES].quantite_utilisee -= Pilotes_a_liberer;
        Aeroport->ressources[PILOTES].quantite_libre += Pilotes_a_liberer;
    
        Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_utilisee -= equipe_a_liberer;
        Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_libre += equipe_a_liberer;
    
        printf(" APRES LIBERATION: Piste(L=%d/U=%d), Gates(L=%d/U=%d)\n",
               Aeroport->ressources[PISTE].quantite_libre, Aeroport->ressources[PISTE].quantite_utilisee,
                Aeroport->ressources[GATES].quantite_libre, Aeroport->ressources[GATES].quantite_utilisee);
        
        // Decharger ce qui peut etre décharcger de l'avion
        p->piste_alloue = 0;
        p->gates_allouee = 0;
        p->Pilotes_alloue = 0;
        p->equipe_alloue = 0;
    }else {

        int piste_a_liberer = a->piste_alloue + a->piste_demande;
        int gates_a_liberer = a->gates_allouee + a->gates_demandee; 
        int equipe_a_liberer = a->equipe_alloue + a->equipe_demande;
    
        printf("  A liberer: P%d G%d E%d (MAX de l'avion)\n",
           piste_a_liberer, gates_a_liberer, equipe_a_liberer);
    
        // Libérer TOUTES les ressources (basé sur le MAX)
        Aeroport->ressources[PISTE].quantite_utilisee -= piste_a_liberer;
        Aeroport->ressources[PISTE].quantite_libre += piste_a_liberer;
    
        Aeroport->ressources[GATES].quantite_utilisee -= gates_a_liberer;
        Aeroport->ressources[GATES].quantite_libre += gates_a_liberer;
    
        Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_utilisee -= equipe_a_liberer;
        Aeroport->ressources[EQUIPE_MAINTENANCE].quantite_libre += equipe_a_liberer;
    
        printf(" APRES LIBERATION: Piste(L=%d/U=%d), Gates(L=%d/U=%d)\n",
               Aeroport->ressources[PISTE].quantite_libre, Aeroport->ressources[PISTE].quantite_utilisee,
                Aeroport->ressources[GATES].quantite_libre, Aeroport->ressources[GATES].quantite_utilisee);
        
        p->Pilotes_alloue = a->Pilotes_alloue + a->Pilotes_demande; ; 
        // Decharger ce qui peut etre décharcger de l'avion
        p->piste_alloue = 0;
        p->gates_allouee = 0;
        p->equipe_alloue = 0;
    }
    
    p->etat = 3; // Terminé
    p->progression = 100.0;
    
    printf("=== %s A TOUT LIBERE ===\n\n", p->nom);
    Aeroport->avions_termines++;
}

void calculpriorite(AEROPORT *Aeroport, int id_Avions){
    if (id_Avions < 0 || id_Avions >= Aeroport->nb_Avions) return;
    Avions *a = &Aeroport->Avions[id_Avions];
    int pounds =  a->piste_demande * 3 + a->Pilotes_demande * 2 + a->gates_demandee + a->equipe_demande ; 
    a->priorite = pounds % 5 + 1 ; //pour que les priorité soient dans {1,2,3,4,5}
}

int tous_avions_termines(AEROPORT *Aeroport) {
    for (int i = 0; i < Aeroport->nb_Avions; i++) {
        if (Aeroport->Avions[i].etat != 3) {
            return 0; // Au moins un avion n'est pas terminé
        }
    }
    return 1; // Tous terminés
}