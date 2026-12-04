#pragma once

#include <span>
#include <string>

constexpr int AUCUNE_SALLE = -1;

// Une sortie d'une salle : ce qui se passe quand le joueur va dans une direction.
struct Sortie
{
	const char* direction;                                     // "nord", "sud", "est" ou "ouest"
	const char* message;                                       // affiché quand le joueur prend cette direction
	int destination = AUCUNE_SALLE;                            // salle d'arrivée (AUCUNE_SALLE : un mur, on affiche juste le message)
	const bool* acces = nullptr;                               // porte fermée tant que *acces est faux (nullptr : toujours ouverte)
	const char* message_ferme = "La porte est verrouillée.\n"; // affiché quand la porte est fermée
};

// Une salle du jeu : ce que fait chaque commande quand le joueur s'y trouve.
// Une action laissée vide (nullptr) donne la réponse par défaut ("Il n'y a personne à qui parler", etc.).
struct Salle
{
	void (*decrire)() = nullptr;           // commande 'regarder', et à l'arrivée dans la salle

	// Commandes 'nord', 'sud', 'est', 'ouest'
	std::span<const Sortie> sorties;       // les directions possibles
	const char* ailleurs = nullptr;        // message pour les directions absentes de 'sorties'
	bool (*aller)(const std::string& direction) = nullptr; // cas particuliers, essayés avant 'sorties' : renvoie false pour laisser faire 'sorties'

	void (*prendre)() = nullptr;           // commande 'prendre'
	void (*parler)() = nullptr;            // commande 'parler'
	bool (*utiliser)(const std::string& objet) = nullptr; // commande 'utiliser' : renvoie false si l'objet ne sert à rien ici
};

// Va dans la salle 'num' du niveau en cours et la décrit
void changer_salle(int num);

// Réponses par défaut
void prendre_default();
void parler_default();
void utiliser_default();

// Le joueur prend 'objet' s'il ne l'a pas déjà pris. Sinon, affiche 'message_deja_pris' (ou la réponse par défaut).
// Renvoie true si le joueur vient de prendre l'objet.
bool prendre_une_fois(const std::string& objet, const char* message, const char* message_deja_pris = nullptr);

// Si 'objet' est la clé 'cle', ouvre la porte (acces devient vrai) et renvoie true. Sinon, renvoie false.
bool ouvrir_avec(const std::string& objet, const std::string& cle, const char* message, bool& acces);
