#pragma once

#include <string>

// Une salle du jeu : ce que fait chaque commande quand le joueur s'y trouve.
// Une action laissée vide (nullptr) donne la réponse par défaut ("Il n'y a personne à qui parler", etc.).
struct Salle
{
	void (*decrire)() = nullptr;                          // commande 'regarder', et à l'arrivée dans la salle
	void (*aller)(const std::string& direction) = nullptr; // commandes 'nord', 'sud', 'est', 'ouest'
	void (*prendre)() = nullptr;                          // commande 'prendre'
	void (*parler)() = nullptr;                           // commande 'parler'
	bool (*utiliser)(const std::string& objet) = nullptr; // commande 'utiliser' : renvoie false si l'objet ne sert à rien ici
};

// Va dans la salle 'num' du niveau en cours et la décrit
void changer_salle(int num);

// Réponses par défaut
void prendre_default();
void parler_default();
void utiliser_default();
