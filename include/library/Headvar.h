#ifndef HEADVAR_H
#define HEADVAR_H

#define MAX_Avions 10
#define MAX_RESSOURCES 4
#define Pi 2
#define G 3
#define Plt 8
#define E 5

// Types de ressources système
typedef enum {
    PISTE,
    GATES, 
    PILOTES,
    EQUIPE_MAINTENANCE
} TypeRessource;

// Structure pour une ressource système
typedef struct {
    TypeRessource type;
    char nom[30];
    char unite[10];
    int quantite_totale;
    int quantite_utilisee;
    int quantite_libre;
    float utilisation; // Pourcentage d'utilisation
} RessourceSysteme;

// Structure pour un Avions
typedef struct {
    int pid;
    char nom[50];
    int priorite;           // 1-5 (1=élevé, 5=bas)
    int etat;               // 0=inactif, 1=prêt, 2=en cours, 3=terminé
    float progression;      // 0.0 à 100.0
    int duree_execution;    // en unite_de_temps (en cycle)
    int unite_de_temps_restants;// soit cycles restants
    int cycles_attente;
    
    // Ressources demandées
    int piste_demande;
    int gates_demandee;
    int Pilotes_demande;
    int equipe_demande;
    
    // Ressources allouées
    int piste_alloue;
    int gates_allouee;
    int Pilotes_alloue;
    int equipe_alloue;
    
    
    // Ressources maximales (revendication max - utile pour l'algorithme du banquier)
    int piste_max;
    int gates_max;
    int Pilotes_max;
    int equipe_max;
    
} Avions;

// Structure du système
typedef struct {
    RessourceSysteme ressources[MAX_RESSOURCES];
    Avions Avions[MAX_Avions];
    Avions Save_Avions[MAX_Avions];
    int nb_Avions;
    int nb_ressources;
    int cycle_courant;
    float performance_totale;

    int total_allocations_reussies;
    int total_allocations_echouees;
    int cycles_attente_total;
    int avions_termines;
    float taux_utilisation_moyen;
    int interblocages_detectes;

} AEROPORT;



#endif 