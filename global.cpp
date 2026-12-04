#include "global.h"

int niveau = 1;
int num_salle = 0;

std::vector<std::string> inventaire = { "chocolat" }; // Au début du jeu, le héros a un chocolat dans son inventaire
std::vector<std::string> objets_pris = {};

int num_etage_spacerunner = 4;

bool acces_trone = false;
bool acces_cuisines = false;
bool acces_salle3 = false;
bool acces_salle4 = false;
bool acces_cuisines2 = false;
bool acces_salle19 = false;
bool acces_moteur = false;
bool acces_femmes = false;

bool princesse = false;
bool porte1_ouverte = false;
bool porte2_ouverte = false;

bool salle_d_eau = false;
bool chat_parti = false;
bool coffre_ouvert = false;
bool couvercle_debloque = false;
bool tube_change = false;
bool compartiment_nettoye = false;
bool moteur_repare = false;
bool remonte_passerelle = false;
bool decollage_possible = false;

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
