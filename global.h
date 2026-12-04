#pragma once

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

extern int niveau;    // Niveau du jeu en cours
extern int num_salle; // Numéro de la salle où se trouve le joueur

extern std::vector<std::string> inventaire;  // Contenu de l'inventaire
extern std::vector<std::string> objets_pris; // Tous les objets déjà récupérés (même ceux qui ont été utilisés depuis)

extern bool jeu_fini; // Le joueur a-t-il terminé le jeu ?

// Petites fonctions pour manipuler l'inventaire
bool possede(const std::string& objet);       // L'objet est-il dans l'inventaire ?
bool deja_pris(const std::string& objet);     // L'objet a-t-il déjà été récupéré (qu'il soit encore dans l'inventaire ou non) ?
bool deja_utilise(const std::string& objet);  // L'objet a-t-il été récupéré puis utilisé (il n'est plus dans l'inventaire) ?
void ramasser(const std::string& objet);      // Ajoute l'objet à l'inventaire et le marque comme récupéré
void retirer(const std::string& objet);       // Enlève l'objet de l'inventaire (quand il a été utilisé)
