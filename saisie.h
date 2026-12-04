#pragma once

#include <string>

// Tout ce que le joueur tape passe par ici. Le texte est mis en minuscules et sans accents
// ("Utiliser Clé1" devient "utiliser cle1"), pour que le joueur puisse écrire comme il veut.

// Lit une ligne. Renvoie false quand il n'y a plus rien à lire (fenêtre fermée, Ctrl+Z, fin du fichier).
bool lire_ligne(std::string& ligne);

// Pour les questions posées en cours de partie (étage, mot de passe...) : renvoie "" s'il n'y a plus rien à lire
std::string lire_reponse();
