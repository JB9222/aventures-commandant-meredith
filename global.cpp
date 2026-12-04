#include "global.h"

int niveau = 1;
int num_salle = 0;

std::vector<std::string> inventaire = { "chocolat" }; // Au début du jeu, le héros a un chocolat dans son inventaire
std::vector<std::string> objets_pris = {};

bool jeu_fini = false;

bool possede(const std::string& objet)
{
	return std::find(inventaire.begin(), inventaire.end(), objet) != inventaire.end();
}

bool deja_pris(const std::string& objet)
{
	return std::find(objets_pris.begin(), objets_pris.end(), objet) != objets_pris.end();
}

bool deja_utilise(const std::string& objet)
{
	return deja_pris(objet) && !possede(objet);
}

void ramasser(const std::string& objet)
{
	objets_pris.push_back(objet);
	inventaire.push_back(objet);
}

void retirer(const std::string& objet)
{
	auto position = std::find(inventaire.begin(), inventaire.end(), objet);
	if (position != inventaire.end()) inventaire.erase(position);
}
