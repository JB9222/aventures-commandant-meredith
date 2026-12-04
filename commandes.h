#pragma once

#include <string>

// Exécute une commande du joueur ('nord', 'prendre', 'utiliser clé'...)
void commandes(const std::string& commande, const std::string& nom);

// Décrit la salle où se trouve le joueur
void afficher_description_salle();
