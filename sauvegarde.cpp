#include "sauvegarde.h"
#include "commandes.h"
#include "global.h"
#include "niveau1.h"
#include "niveau2.h"
#include "saisie.h"
#include <fstream>
#include <map>
#include <sstream>

// Le fichier de sauvegarde, dans le dossier d'où le jeu est lancé. C'est un simple fichier texte :
//   niveau 2
//   salle 5
//   inventaire chocolat clé1 tube
//   niveau2.acces_infirmerie 1
//   ...
static const char* const FICHIER = "sauvegarde.txt";

// Les variables de chaque niveau, enregistrées avec un préfixe ("niveau1.acces_cuisines")
// car deux niveaux peuvent avoir une variable du même nom
struct Groupe
{
	const char* prefixe;
	std::span<const VariableSauvegardee> variables;
};

static std::vector<Groupe> groupes()
{
	return {
		{ "niveau1.", niveau1::variables_a_sauvegarder() },
		{ "niveau2.", niveau2::variables_a_sauvegarder() },
	};
}

static bool salle_existe(int num_niveau, int num)
{
	if (num < 0) return false;
	if (num_niveau == 1) return num < niveau1::NOMBRE_DE_SALLES;
	if (num_niveau == 2) return num < niveau2::NOMBRE_DE_SALLES;
	return false;
}

// "chocolat clé1 tube" <-> { "chocolat", "clé1", "tube" }
static std::string en_texte(const std::vector<std::string>& objets)
{
	std::string texte;
	for (const std::string& objet : objets) texte += " " + objet;
	return texte;
}

static std::vector<std::string> en_liste(const std::string& texte)
{
	std::vector<std::string> objets;
	std::istringstream mots(texte);
	std::string objet;
	while (mots >> objet) objets.push_back(objet);
	return objets;
}

// Renvoie false si le texte n'est pas un nombre entier
static bool lire_nombre(const std::string& texte, int& nombre)
{
	std::istringstream flux(texte);
	return (flux >> nombre) && (flux >> std::ws).eof();
}

void sauvegarder()
{
	std::ofstream fichier(FICHIER);
	fichier << "# Sauvegarde des Aventures du Commandant Meredith et de la Princesse d'Iota Mira\n";
	fichier << "niveau " << niveau << "\n";
	fichier << "salle " << num_salle << "\n";
	fichier << "inventaire" << en_texte(inventaire) << "\n";
	fichier << "objets_pris" << en_texte(objets_pris) << "\n";
	for (const Groupe& groupe : groupes())
		for (const VariableSauvegardee& variable : groupe.variables)
			fichier << groupe.prefixe << variable.nom << " " << (variable.oui_non ? *variable.oui_non : *variable.nombre) << "\n";
	fichier.close();

	if (fichier) std::cout << "Partie sauvegardée. Tapez 'charger' pour la reprendre plus tard.\n";
	else std::cout << "Impossible d'enregistrer la partie.\n";
}

void charger()
{
	std::ifstream fichier(FICHIER);
	if (!fichier)
	{
		std::cout << "Aucune partie sauvegardée.\n";
		return;
	}

	// Chaque ligne : un nom, une espace, puis la valeur
	std::map<std::string, std::string> valeurs;
	std::string ligne;
	while (std::getline(fichier, ligne))
	{
		if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
		if (ligne.empty() || ligne[0] == '#') continue;
		size_t espace = ligne.find(' ');
		valeurs[ligne.substr(0, espace)] = espace == std::string::npos ? "" : ligne.substr(espace + 1);
	}

	// On vérifie tout avant de toucher à la partie en cours
	int nouveau_niveau = 0, nouvelle_salle = 0;
	bool correct = lire_nombre(valeurs["niveau"], nouveau_niveau) && lire_nombre(valeurs["salle"], nouvelle_salle)
		&& salle_existe(nouveau_niveau, nouvelle_salle);
	for (const Groupe& groupe : groupes())
		for (const VariableSauvegardee& variable : groupe.variables)
		{
			auto valeur = valeurs.find(groupe.prefixe + std::string(variable.nom));
			int nombre;
			if (valeur != valeurs.end() && !lire_nombre(valeur->second, nombre)) correct = false;
		}
	if (!correct)
	{
		std::cout << "La sauvegarde est abîmée : impossible de la charger.\n";
		return;
	}

	std::cout << "Reprendre la partie sauvegardée ? La partie en cours sera perdue. [oui/non]\n";
	if (lire_reponse() != "oui")
	{
		std::cout << "Vous poursuivez la partie en cours.\n";
		return;
	}

	niveau = nouveau_niveau;
	num_salle = nouvelle_salle;
	inventaire = en_liste(valeurs["inventaire"]);
	objets_pris = en_liste(valeurs["objets_pris"]);
	for (const Groupe& groupe : groupes())
		for (const VariableSauvegardee& variable : groupe.variables)
		{
			// Une variable absente (sauvegarde d'une version plus ancienne du jeu) garde sa valeur
			auto valeur = valeurs.find(groupe.prefixe + std::string(variable.nom));
			if (valeur == valeurs.end()) continue;
			int nombre = 0;
			lire_nombre(valeur->second, nombre);
			if (variable.oui_non) *variable.oui_non = nombre != 0;
			else *variable.nombre = nombre;
		}

	std::cout << "Partie chargée !\n\n";
	afficher_description_salle();
}
