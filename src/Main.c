#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include "../include/library/Headvar.h"
#include "../include/library/Initialisation.h"
#include "../include/library/Simulation.h"
#include "../include/library/Allocation_strategy.h"
#include "../include/library/Utilities.h"

#define M_PI 3.14159265358979323846


//Variables globales
AEROPORT Aeroport;
int window_width = 1400;
int window_height = 1000;
int current_page = 1; // 1 = Vue Système par défaut ;2 = vue sur uniquement les avions; 3 = vue sur les stats
int simulation_en_cours = 0;
int strategie_active = 0; 
int Avions_selectionne = -1; // -1 = aucun, 0 à 3 avions
char message[200] = "Systeme d'Allocation des Ressources - Aeroport";
char sjf_stats[100] = "Prochain: Aucun (0 cycle)";
char sjf_current_proocess[50] = "Aucun";


// Palette de couleurs cohérente (tons bleus et verts professionnels)
float color_primary_blue[] = {0.1, 0.3, 0.6};       // Bleu principal
float color_secondary_blue[] = {0.2, 0.5, 0.8};     // Bleu secondaire
float color_light_blue[] = {0.7, 0.85, 1.0};        // Bleu très clair pour fond
float color_accent_green[] = {0.0, 0.6, 0.4};       // Vert d'accent
float color_success_green[] = {0.2, 0.7, 0.3};      // Vert succès
float color_warning_orange[] = {1.0, 0.6, 0.2};     // Orange avertissement
float color_error_red[] = {0.9, 0.2, 0.2};          // Rouge erreur
float color_purple[] = {0.5, 0.2, 0.7};             // Violet
float color_yellow[] = {1.0, 0.8, 0.2};             // Jaune
float color_light_gray[] = {0.95, 0.95, 0.96};      // Gris très clair
float color_medium_gray[] = {0.8, 0.8, 0.82};       // Gris moyen
float color_dark_gray[] = {0.3, 0.3, 0.35};         // Gris foncé
float color_white[] = {1.0, 1.0, 1.0};              // Blanc
float color_black[] = {0.1, 0.1, 0.1};              // Noir

// Fonction pour dessiner l'arrière-plan dégradé
void drawBackground() {
    glBegin(GL_QUADS);
    // Haut - bleu très clair
    glColor3f(0.92, 0.96, 1.0);
    glVertex2f(0, window_height);
    glVertex2f(window_width, window_height);
    // Bas - blanc cassé
    glColor3f(0.98, 0.99, 1.0);
    glVertex2f(window_width, 0);
    glVertex2f(0, 0);
    glEnd();
    
    // Motif subtil en arrière-plan (lignes diagonales très discrètes)
    glColor4f(0.9, 0.93, 0.98, 0.3);
    glLineWidth(1);
    glBegin(GL_LINES);
    for(int i = -window_width; i < window_width + window_height; i += 40) {
        glVertex2f(i, 0); 
        glVertex2f(i + window_height, window_height);
    }
    glEnd();
}

// Fonction pour dessiner du texte 
void drawText(float x, float y, const char* text, void* font) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}

// Fonction pour dessiner un bouton avec effet de profondeur
void drawButton(float x, float y, float width, float height, const char* text, float* color, int is_selected) {
    // Effet de relief
    if (is_selected) {
        // Bouton enfoncé
        glColor3f(color[0]*0.7, color[1]*0.7, color[2]*0.7);
    } else {
        // Bordure ombrée
        glColor3f(color[0]*0.6, color[1]*0.6, color[2]*0.6);
    }
    glBegin(GL_QUADS);
    glVertex2f(x+2, y-2);
    glVertex2f(x + width+2, y-2);
    glVertex2f(x + width+2, y + height-2);
    glVertex2f(x+2, y + height-2);
    glEnd();
    
    // Fond du bouton
    if (is_selected) {
        glColor3f(color[0]*0.9, color[1]*0.9, color[2]*0.9);
    } else {
        glColor3fv(color);
    }
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    // Bordure
    glColor3f(color[0]*0.5, color[1]*0.5, color[2]*0.5);
    glLineWidth(1.5);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    // Texte
    glColor3f(1, 1, 1); // Texte toujours blanc pour meilleur contraste
    int text_width = strlen(text) * 8;
    drawText(x + (width - text_width) / 2, y + height/2 - 4, text, GLUT_BITMAP_HELVETICA_12);
}

// Fonction pour dessiner une barre de progression moderne
void drawProgressBar(float x, float y, float width, float height, float progress, float* color) {
    // Fond de la barre
    glColor3f(0.9, 0.92, 0.95);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    // Barre de progression avec effet de brillance
    glColor3fv(color);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width * progress, y);
    glVertex2f(x + width * progress, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    // Effet de brillance (dégradé léger)
    glColor4f(1, 1, 1, 0.3);
    glBegin(GL_QUADS);
    glVertex2f(x, y + height * 0.6);void comparer_algorithmes();
    glVertex2f(x + width * progress, y + height * 0.6);
    glVertex2f(x + width * progress, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    // Bordure
    glColor3f(0.5, 0.5, 0.55);
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    // Pourcentage
    char percent[10];
    sprintf(percent, "%.0f%%", progress * 100);
    glColor3f(0.2, 0.2, 0.25);
    drawText(x + width + 5, y + height/2 - 4, percent, GLUT_BITMAP_HELVETICA_12);
}

// Barre de stratégies en haut
void drawStrategyBar() {
    // Fond de la barre avec léger dégradé
    glBegin(GL_QUADS);
    glColor3f(0.95, 0.96, 0.98);
    glVertex2f(0, window_height - 100);
    glVertex2f(window_width, window_height - 100);
    glColor3f(0.9, 0.93, 0.97);
    glVertex2f(window_width, window_height);
    glVertex2f(0, window_height);
    glEnd();
    
    // Bordure supérieure accentuée
    glColor3fv(color_primary_blue);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(0, window_height);
    glVertex2f(window_width, window_height);
    glEnd();
    
    // Bordure inférieure
    glColor3f(0.7, 0.75, 0.8);
    glLineWidth(1);
    glBegin(GL_LINES);
    glVertex2f(0, window_height - 100);
    glVertex2f(window_width, window_height - 100);
    glEnd();
    
    // Titre
    glColor3fv(color_primary_blue);
    drawText(50, window_height - 30, "STRATEGIES D'ALLOCATION:", GLUT_BITMAP_HELVETICA_12);
    
    // Boutons des stratégies
    drawButton(250, window_height - 70, 200, 40, "STATIQUE", color_primary_blue, strategie_active == 1);
    drawButton(470, window_height - 70, 200, 40, "DYNAMIQUE : BANQUIER", color_accent_green, strategie_active == 2);
    drawButton(690, window_height - 70, 200, 40, "OPTIMALE", color_purple, strategie_active == 3);
    
    // Indicateur de stratégie active
    if (strategie_active > 0) {
        glColor3fv(color_accent_green);
        char active_str[50];
        switch(strategie_active) {
            case 1: strcpy(active_str, " STATIQUE ACTIF"); break;
            case 2: strcpy(active_str, " ALGORITHME DYNAMIQUE"); break;
            case 3: strcpy(active_str, " OPTIMALE ACTIF"); break;
        }
        drawText(1000, window_height - 50, active_str, GLUT_BITMAP_HELVETICA_12);
    }
}

// Barre de navigation fixe en bas
void drawNavigationBar() {
    // Fond de la barre avec dégradé
    glBegin(GL_QUADS);
    glColor3f(0.25, 0.35, 0.5);
    glVertex2f(0, 0);
    glVertex2f(window_width, 0);
    glColor3f(0.15, 0.25, 0.4);
    glVertex2f(window_width, 80);
    glVertex2f(0, 80);
    glEnd();
    
    // Bordure supérieure
    glColor3f(0.4, 0.5, 0.7);
    glLineWidth(2);
    glBegin(GL_LINES);
    glVertex2f(0, 80);
    glVertex2f(window_width, 80);
    glEnd();
    
    // Boutons de navigation
    drawButton(50, 20, 150, 40, "VUE SYSTEME", color_secondary_blue, current_page == 1);
    drawButton(220, 20, 150, 40, "STATISTIQUES", color_accent_green, current_page == 2);
    
    // Bouton contrôle simulation
    if (!simulation_en_cours) {
        drawButton(750, 20, 150, 40, "DEMARRER", color_success_green, 0);
    } else {
        drawButton(750, 20, 150, 40, "PAUSE", color_warning_orange, 0);
    }
    
    drawButton(920, 20, 150, 40, "RESET", color_warning_orange, 0);
    drawButton(1090, 20, 150, 40, "QUITTER", color_medium_gray, 0);
    
}

// Fonction pour dessiner un Avions avec design moderne
void drawAvionsCard(float x, float y, float width, float height, Avions *p, int id) {
    // Fond de la carte avec ombre portée
    if (Avions_selectionne == id) {
        // Carte sélectionnée - fond bleu clair
        glColor3f(0.9, 0.95, 1.0);
    } else {
        // Carte normale - fond blanc
        glColor3f(0.98, 0.99, 1.0);
    }
    
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    // Bordure colorée selon l'état
    float* border_color;
    switch(p->etat) {
        case 0: border_color = color_medium_gray; break; // INACTIF
        case 1: border_color = color_yellow; break;      // PRET
        case 2: border_color = color_success_green; break; // EXECUTION
        case 3: border_color = color_primary_blue; break; // TERMINE
    }
    
    if (Avions_selectionne == id) {
        glColor3fv(color_secondary_blue);
        glLineWidth(3);
    } else {
        glColor3fv(border_color);
        glLineWidth(2);
    }
    
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    glLineWidth(1);
    
    // Contenu de la carte
    glColor3fv(color_black);
    
    // En-tête avec fond coloré
    glColor3fv(border_color);
    glBegin(GL_QUADS);
    glVertex2f(x, y + height - 25);
    glVertex2f(x + width, y + height - 25);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    
    glEnd();
    
    // PID et Nom (texte blanc sur fond coloré)
    glColor3f(1, 1, 1);
    char title[100];
    sprintf(title, "PID: %d - %s", p->pid, p->nom);
    drawText(x + 10, y + height - 18, title, GLUT_BITMAP_HELVETICA_12);
    
    glColor3fv(color_black);
    
    // État
    char etat_str[20];
    float* etat_color;
    switch(p->etat) {
        case 0: strcpy(etat_str, " INACTIF"); etat_color = color_medium_gray; break;
        case 1: strcpy(etat_str, " PRET"); etat_color = color_yellow; break;
        case 2: strcpy(etat_str, " EXECUTION"); etat_color = color_success_green; break;
        case 3: strcpy(etat_str, " TERMINE"); etat_color = color_primary_blue; break;
    }
    
    glColor3fv(etat_color);
    drawText(x + 10, y + height - 45, etat_str, GLUT_BITMAP_HELVETICA_12);
    glColor3fv(color_black);
    
    // Progression
    drawText(x + 10, y + height - 85, "Progression:", GLUT_BITMAP_HELVETICA_12);
    drawProgressBar(x + 100, y + height - 87, width - 120, 12, p->progression / 100.0, etat_color);
    
    // Ressources demandées/allouées
    char res_piste[50], res_gate[50], res_Pilotes[50], res_equipe[50];
    sprintf(res_piste, "PISTES: %d|%d piste(s)", p->piste_alloue, p->piste_demande);
    sprintf(res_gate, "GATES: %d|%d porte(s)", p->gates_allouee, p->gates_demandee);
    sprintf(res_Pilotes, "PILOTES: %d|%d Pilotes", p->Pilotes_alloue, p->Pilotes_demande);
    sprintf(res_equipe, "EQUIPE: %d|%d equipe(s)", p->equipe_alloue, p->equipe_demande);
    
    drawText(x + 10, y + height - 110, res_piste, GLUT_BITMAP_HELVETICA_12);
    drawText(x + 10, y + height - 130, res_gate, GLUT_BITMAP_HELVETICA_12);
    drawText(x + width/2, y + height - 110, res_Pilotes, GLUT_BITMAP_HELVETICA_12);
    drawText(x + width/2, y + height - 130, res_equipe, GLUT_BITMAP_HELVETICA_12);
    
    // Temps d'exécution
    char temps_str[50];
    sprintf(temps_str, "Cycles: %d/%d", 
            p->duree_execution - p->unite_de_temps_restants, p->duree_execution);
    drawText(x + 10, y + 15, temps_str, GLUT_BITMAP_HELVETICA_12);
    
    // Bouton de sélection
    if (Avions_selectionne == id) {
        drawButton(x + width - 90, y + 5, 85, 25, "OK GREAT!", color_accent_green, 1);
    } else {
        drawButton(x + width - 100, y + 5, 95, 25, "SELECTIONNER", color_medium_gray, 0);
    }
}

// Page Vue Système
void drawSystemPage() {
    // Zone de contenu (entre les barres)
    int content_y_start = window_height - 250;
    
    glColor3fv(color_primary_blue);
    drawText(window_width/2 - 180, content_y_start + 100, "VUE SYSTEME - ETAT DES RESSOURCES", GLUT_BITMAP_TIMES_ROMAN_24);
    
    // Ressources système
    float card_width = (window_width - 100) / 2;
    float card_height = 120;
    
    for (int i = 0; i < Aeroport.nb_ressources; i++) {
        int row = i / 2;
        int col = i % 2;
        
        float x = 50 + col * (card_width + 20);
        float y = content_y_start - 80 - row * (card_height + 20);
        
        RessourceSysteme *r = &Aeroport.ressources[i];
        
        // Carte ressource avec ombre
        glColor3f(0.98, 0.99, 1.0);
        glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + card_width, y);
        glVertex2f(x + card_width, y + card_height);
        glVertex2f(x, y + card_height);
        glEnd();
        
        // Bordure colorée
        glColor3fv(color_secondary_blue);
        glLineWidth(2);
        glBegin(GL_LINE_LOOP);
        glVertex2f(x, y);
        glVertex2f(x + card_width, y);
        glVertex2f(x + card_width, y + card_height);
        glVertex2f(x, y + card_height);
        glEnd();
        
        // Contenu
        glColor3fv(color_primary_blue);
        drawText(x + 20, y + card_height - 30, r->nom, GLUT_BITMAP_HELVETICA_12);
        
        char details[100];
        sprintf(details, "Utilise: %d %s / %d %s", 
                r->quantite_utilisee, r->unite, r->quantite_totale, r->unite);
        drawText(x + 20, y + card_height - 50, details, GLUT_BITMAP_HELVETICA_12);
        
        sprintf(details, "Libre: %d %s", r->quantite_libre, r->unite);
        drawText(x + 20, y + card_height - 70, details, GLUT_BITMAP_HELVETICA_12);
        
        // Barre d'utilisation
        drawProgressBar(x + 20, y + 25, card_width - 40, 20, r->utilisation / 100.0, color_secondary_blue);
        
        // Pourcentage
        sprintf(details, "Utilisation: %.1f%%", r->utilisation);
        drawText(x + 20, y + 10, details, GLUT_BITMAP_HELVETICA_12);
    }
    
    // Avions vue recapitulative
    glColor3fv(color_primary_blue);
    drawText(50, content_y_start - 250, "Avions de l'AEROPORT:", GLUT_BITMAP_HELVETICA_18);
    
    float proc_card_width = (window_width - 100) / 4;
    float proc_card_height = 180;
    
    for (int i = 0; i < Aeroport.nb_Avions; i++) {
        float x = 50 + i * (proc_card_width + 20);
        float y = content_y_start - 400;
        
        drawAvionsCard(x - 20, y - 65, proc_card_width, proc_card_height, &Aeroport.Avions[i], i);
    }
}

void drawStatistiquesPage() {
    int content_y_start = window_height - 500;
    
    glColor3fv(color_primary_blue);
    drawText(window_width/2 - 150, content_y_start + 250, "STATISTIQUES DE PERFORMANCE", GLUT_BITMAP_TIMES_ROMAN_24);
    
    // Nom de la stratégie active
    char strategie_nom[100];
    switch(strategie_active) {
        case 1: strcpy(strategie_nom, "Strategie Active: ALLOCATION STATIQUE"); break;
        case 2: strcpy(strategie_nom, "Strategie Active: ALGORITHME DU BANQUIER"); break;
        case 3: strcpy(strategie_nom, "Strategie Active: APPROCHE DYNAMIQUE"); break;
        default: strcpy(strategie_nom, "Aucune strategie active"); break;
    }
    glColor3fv(color_accent_green);
    drawText(50, content_y_start - 90, strategie_nom, GLUT_BITMAP_HELVETICA_18);
    
    // Carte 1: Statistiques générales
    float card_x = 50;
    float card_y = content_y_start - 180;
    float card_width = (window_width - 100) / 2;
    float card_height = 250;
    
    // Fond carte 1
    glColor3f(0.98, 0.99, 1.0);
    glBegin(GL_QUADS);
    glVertex2f(card_x, card_y);
    glVertex2f(card_x + card_width, card_y);
    glVertex2f(card_x + card_width, card_y + card_height);
    glVertex2f(card_x, card_y + card_height);
    glEnd();
    
    // Bordure carte 1
    glColor3fv(color_secondary_blue);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glVertex2f(card_x, card_y);
    glVertex2f(card_x + card_width, card_y);
    glVertex2f(card_x + card_width, card_y + card_height);
    glVertex2f(card_x, card_y + card_height);
    glEnd();

    // Titre carte 1
    glColor3fv(color_primary_blue);
    drawText(card_x + 20, card_y + card_height - 30, "STATISTIQUES GENERALES", GLUT_BITMAP_HELVETICA_18);
    
    // Contenu carte 1
    glColor3fv(color_black);
    char stat[100];
    
    sprintf(stat, "Cycles ecoules: %d", Aeroport.cycle_courant);
    drawText(card_x + 20, card_y + card_height - 60, stat, GLUT_BITMAP_HELVETICA_12);
    
    sprintf(stat, "Allocations reussies: %d", Aeroport.total_allocations_reussies);
    drawText(card_x + 20, card_y + card_height - 85, stat, GLUT_BITMAP_HELVETICA_12);
    
    sprintf(stat, "Allocations echouees: %d", Aeroport.total_allocations_echouees);
    drawText(card_x + 20, card_y + card_height - 110, stat, GLUT_BITMAP_HELVETICA_12);
    
    sprintf(stat, "Avions termines: %d / %d", Aeroport.avions_termines, Aeroport.nb_Avions);
    drawText(card_x + 20, card_y + card_height - 135, stat, GLUT_BITMAP_HELVETICA_12);
    
    sprintf(stat, "Total cycles d'attente: %d", Aeroport.cycles_attente_total);
    drawText(card_x + 20, card_y + card_height - 160, stat, GLUT_BITMAP_HELVETICA_12);
    
    float taux_succes = 0.0;
    int total = Aeroport.total_allocations_reussies + Aeroport.total_allocations_echouees;
    if (total > 0) {
        taux_succes = ((float)Aeroport.total_allocations_reussies / total) * 100.0;
    }
    sprintf(stat, "Taux de succes: %.1f%%", taux_succes);
    drawText(card_x + 20, card_y + card_height - 185, stat, GLUT_BITMAP_HELVETICA_12);
    
    // Barre de progression du taux de succès
    drawProgressBar(card_x + 20, card_y + 30, card_width - 40, 20, taux_succes / 100.0, color_success_green);
    
}


// Fonction d'affichage principale
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    
    // Configuration de la vue
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, window_width, 0, window_height);
    glMatrixMode(GL_MODELVIEW);
    
    // Dessiner l'arrière-plan
    drawBackground();
    
    // Dessiner les barres fixes
    drawStrategyBar();
    drawNavigationBar();
    
    // Dessiner la page courante
    switch(current_page) {
        case 1: drawSystemPage(); break;
        case 2: drawStatistiquesPage(); break;
    }
    
    glutSwapBuffers();
}

// Gestion des clics de souris
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int mouse_x = x;
        int mouse_y = window_height - y;
        
        // Zone de la barre des stratégies (en haut)
        if (mouse_y >= window_height - 100 && mouse_y <= window_height) {
            // Boutons des stratégies
            if (mouse_x >= 250 && mouse_x <= 450 && mouse_y >= window_height - 70 && mouse_y <= window_height - 30) {
                strategie_active = 1; // statique
                // Appliquer la stratégie
                allocation_statique(&Aeroport);
            }
            else if (mouse_x >= 470 && mouse_x <= 670 && mouse_y >= window_height - 70 && mouse_y <= window_height - 30) {
                strategie_active = 2; // dynamique
                allocation_dynamique_Algorithme_du_Banquier(&Aeroport);
            }
            else if (mouse_x >= 690 && mouse_x <= 990 && mouse_y >= window_height - 70 && mouse_y <= window_height - 30) {
                strategie_active = 3; // optimale
                allocation_optimale(&Aeroport);
            }
        }
        
        // Zone de la barre de navigation (en bas)
        else if (mouse_y >= 0 && mouse_y <= 80) {
            if (mouse_x >= 50 && mouse_x <= 200) current_page = 1;
            else if (mouse_x >= 220 && mouse_x <= 370) current_page = 2;
            else if (mouse_x >= 750 && mouse_x <= 900) {
                simulation_en_cours = !simulation_en_cours;
            }
            else if (mouse_x >= 920 && mouse_x <= 1070) {
                // Reset
                initialiser_Aeroport(&Aeroport);
                simulation_en_cours = 0;
                strategie_active = 0;
                Avions_selectionne = -1;

            }
            else if (mouse_x >= 1090 && mouse_x <= 1240) {
                exit(0);
            }
        }
        
        // Zone de contenu principale
        else {
            // Gestion de la sélection des Avions
            if (current_page == 1 || current_page == 2) {
                // Calculer les positions des cartes Avions
                for (int i = 0; i < Aeroport.nb_Avions; i++) {
                    float card_x, card_y, card_width, card_height;
                    
                    if (current_page == 1) {
                        // Vue système - cartes compactes
                        card_width = (window_width - 100) / 4;
                        card_height = 180;
                        card_x = 50 + i * (card_width + 20);
                        card_y = window_height - 120 - 600;
                    } else {
                        // Page Avions - cartes détaillées
                        card_width = window_width - 100;
                        card_height = 180;
                        card_x = 50;
                        card_y = window_height - 120 - 100 - i * (card_height + 20);
                    }
                    
                    // Bouton de sélection (en bas à droite de la carte)
                    float button_x = card_x + card_width - 100;
                    float button_y = card_y + 5;
                    
                    if (mouse_x >= button_x && mouse_x <= button_x + 90 &&
                        mouse_y >= button_y && mouse_y <= button_y + 25) {
                        Avions_selectionne = i;
                        break;
                    }
                }
            }
        }
        
        glutPostRedisplay();
    }
}

// Fonction de timer pour la simulation en temps réel
void timer(int value) {
    if (simulation_en_cours) {
        // Exécuter un cycle de simulation
        executer_cycle(&Aeroport);
        
        // Si une stratégie est active, réappliquer l'allocation
        if (strategie_active > 0) {
            switch(strategie_active) {
                case 1: allocation_statique(&Aeroport); break;
                case 2: allocation_dynamique_Algorithme_du_Banquier(&Aeroport); break;
                case 3: allocation_optimale(&Aeroport); break;
            }
        }
        
        glutPostRedisplay();
    }
    
    // Rappeler le timer toutes les 500ms
    glutTimerFunc(500, timer, 0);
}

// Redimensionnement
void reshape(int w, int h) {
    window_width = w;
    window_height = h;
    glViewport(0, 0, w, h);
}

// Fonction principale
int main(int argc, char** argv) {
    // Initialisation du système
    initialiser_Aeroport(&Aeroport);
    
    // Initialisation de GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(window_width, window_height);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Systeme d'Allocation des Ressources - Aeroport");
    
    // Configuration OpenGL
    glClearColor(1.0, 1.0, 1.0, 1.0);
    
    // Enregistrement des callbacks
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    
    // Démarrer le timer pour la simulation en temps réel
    glutTimerFunc(500, timer, 0);
    
    printf("=== SYSTEME D'ALLOCATION DES RESSOURCES - Aeroport ===\n");
    printf("Instructions:\n");
    printf("1. Choisissez une strategie dans la barre du haut\n");
    printf("2. Selectionnez un Avions en cliquant dessus\n");
    printf("3. Lancez la simulation avec le bouton DEMARRER\n");
    printf("4. Observez l'evolution en temps reel!\n");
    
    // Lancement de la boucle principale
    glutMainLoop();
    
    return 0;
}