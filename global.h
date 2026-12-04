#pragma once

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

extern int niveau;    // Niveau du jeu en cours
extern int num_salle; // Numéro de la salle où se trouve le joueur

extern std::vector<std::string> inventaire;  // Contenu de l'inventaire
extern std::vector<std::string> objets_pris; // Tous les objets déjà récupérés (même ceux qui ont été utilisés depuis)

extern int num_etage_spacerunner; // de -1 (pour le moteur supralumique) à 4 (la passerelle)

extern bool acces_trone;     // Au début du jeu, on ne peut pas accéder à la salle du trône
extern bool acces_cuisines;  // Au début du jeu, on ne peut pas accéder aux cuisines
extern bool acces_salle3;    // Au début du jeu, on ne peut pas accéder à la salle numéro 3 du niveau 2
extern bool acces_salle4;    // Au début du jeu, on ne peut pas accéder à la salle numéro 4 du niveau 2
extern bool acces_cuisines2; // Au début du jeu, on ne peut pas accéder aux cuisines (salle 15 du niveau 2)
extern bool acces_salle19;   // Au début du jeu, on ne peut pas accéder à la salle numéro 19 du niveau 2
extern bool acces_moteur;    // Au début du jeu, on ne peut pas accéder à la salle des machines
extern bool acces_femmes;    // Au début du jeu, on ne peut pas accéder à la salle d'eau des femmes

extern bool princesse;      // Le joueur est-il allé parler à la Princesse Roryn ?
extern bool porte1_ouverte; // Le joueur a-t-il fouillé la salle de bains de la Princesse Roryn ?
extern bool porte2_ouverte; // Le joueur a-t-il fouillé la chambre de la Princesse Roryn ?

extern bool salle_d_eau;          // Le joueur est-il entré dans la salle d'eau du Spacerunner ?
extern bool chat_parti;           // Le joueur a-t-il fait fuir Félicie le chat ?
extern bool coffre_ouvert;        // Le joueur a-t-il ouvert le coffre-fort de l'infirmerie ?
extern bool couvercle_debloque;   // Le joueur a-t-il débloqué le couvercle ?
extern bool tube_change;          // Le joueur a-t-il changé le tube d'antimatière ?
extern bool compartiment_nettoye; // Le joueur a-t-il nettoyé le compartiment avec la serviette ?
extern bool moteur_repare;        // Le joueur a-t-il réparé le moteur ?
extern bool remonte_passerelle;   // Le joueur a-t-il annoncé la réparation du moteur sur la passerelle ?
extern bool decollage_possible;   // Detmer et van Houten ont-ils reçu ce qu'ils réclamaient ? Plus rien ne s'oppose alors au décollage

extern bool jeu_fini; // Le joueur a-t-il terminé le jeu ?

// Petites fonctions pour manipuler l'inventaire
bool possede(const std::string& objet);       // L'objet est-il dans l'inventaire ?
bool deja_pris(const std::string& objet);     // L'objet a-t-il déjà été récupéré (qu'il soit encore dans l'inventaire ou non) ?
bool deja_utilise(const std::string& objet);  // L'objet a-t-il été récupéré puis utilisé (il n'est plus dans l'inventaire) ?
void ramasser(const std::string& objet);      // Ajoute l'objet à l'inventaire et le marque comme récupéré
void retirer(const std::string& objet);       // Enlève l'objet de l'inventaire (quand il a été utilisé)
