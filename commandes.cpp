#include "affichage.h"
#include "commandes.h"
#include "global.h"
#include "niveau1.h"
#include "niveau2.h"
#include "saisie.h"
#include "salle.h"
#include "sauvegarde.h"

// Chaque commande est transmise à la salle où se trouve le joueur.
// Les salles elles-mêmes sont décrites dans niveau1.cpp et niveau2.cpp.

static const Salle& salle_actuelle()
{
	static const Salle a_ecrire{}; // Le niveau 3 reste à écrire
	if (niveau == 1) return niveau1::salle(num_salle);
	if (niveau == 2) return niveau2::salle(num_salle);
	return a_ecrire;
}

void changer_salle(int num)
{
	num_salle = num;
	afficher_description_salle();
}

void afficher_description_salle()
{
	const Salle& salle = salle_actuelle();
	if (salle.decrire) salle.decrire();
}

void prendre_default()
{
	std::cout << "Il n'y a pas d'objet à prendre dans cette pièce.\n";
}

void parler_default()
{
	std::cout << "Il n'y a personne à qui parler.\n";
}

void utiliser_default()
{
	std::cout << "Vous ne pouvez pas utiliser cet objet ici.\n";
}

bool prendre_une_fois(const std::string& objet, const char* message, const char* message_deja_pris)
{
	if (deja_pris(objet))
	{
		if (message_deja_pris) std::cout << message_deja_pris;
		else prendre_default();
		return false;
	}
	std::cout << message;
	ramasser(objet);
	return true;
}

bool ouvrir_avec(const std::string& objet, const std::string& cle, const char* message, bool& acces)
{
	if (objet != cle) return false;
	std::cout << message;
	retirer(objet);
	acces = true;
	return true;
}

// Le joueur va dans une direction : d'abord les cas particuliers de la salle, puis ses sorties
static void aller(const Salle& salle, const std::string& direction)
{
	if (salle.aller && salle.aller(direction)) return;

	for (const Sortie& sortie : salle.sorties)
	{
		if (direction != sortie.direction) continue;
		if (sortie.acces && !*sortie.acces) std::cout << sortie.message_ferme;
		else
		{
			std::cout << sortie.message;
			if (sortie.destination != AUCUNE_SALLE) changer_salle(sortie.destination);
		}
		return;
	}
	if (salle.ailleurs) std::cout << salle.ailleurs;
}

// Les objets qui s'utilisent n'importe où. Renvoie false si l'objet n'en fait pas partie.
static bool utiliser_partout(const std::string& nom)
{
	if (nom == "chocolat")
	{
		std::cout << "Vous mangez le chocolat. C'est très bon, mais vous vous dites que cela ne va pas vous servir à grand chose...\n";
		retirer(nom);
	}
	else if (nom == "note1") std::cout << "'alphabetatango'\n";
	else if (nom == "note2") std::cout << "'noiamyourfather'\n";
	else if (nom == "liste") std::cout << "'Au milieu de la Mer, vivait un Kraken près d'une île Arboricole, avec du sable pareil à du Sucre...'\n";
	else if (nom == "dossiers")
	{
		std::cout <<
			"Quel dossier voulez-vous consulter ? [1/2/3/4/5/6]\n"
			"1. Commandant Lance Meredith\n"
			"2. Lieutenant Commandeur Sugar van Houten\n"
			"3. Lieutenant Benjamin Wong\n"
			"4. Lieutenant Brody Detmer\n"
			"5. Lieutenant Amelia D. Brett\n"
			"6. Lieutenant Edgar Lawrence\n";
		afficher_dossier(lire_reponse());
	}
	else if (nom == "pistolet")
	{
		// À compléter au niveau 3
		std::cout << "Vous ne pouvez pas utiliser cet objet ici. C'est trop dangereux.\n";
	}
	else return false;
	return true;
}

static void utiliser(const std::string& nom)
{
	if (nom.empty())
	{
		std::cout << "Je ne sais pas quel objet je dois utiliser...\n";
		return;
	}
	if (!possede(nom))
	{
		std::cout << "Il n'y a pas de '" << nom << "' dans l'inventaire.\n";
		return;
	}

	// D'abord ce que l'objet fait dans cette salle, puis ce qu'il fait partout
	const Salle& salle = salle_actuelle();
	if (salle.utiliser && salle.utiliser(nom)) return;
	if (utiliser_partout(nom)) return;
	utiliser_default(); // y compris le gant, qui ne sert à rien pour l'instant
}

void commandes(const std::string& commande, const std::string& nom)
{
	const Salle& salle = salle_actuelle();

	if (commande == "nord" || commande == "sud" || commande == "est" || commande == "ouest") aller(salle, commande);
	else if (commande == "aide") afficher_aide();
	else if (commande == "examiner") afficher_examiner(nom);
	else if (commande == "inventaire") afficher_inventaire();
	else if (commande == "parler")
	{
		if (salle.parler) salle.parler();
		else parler_default();
	}
	else if (commande == "prendre")
	{
		if (salle.prendre) salle.prendre();
		else prendre_default();
	}
	else if (commande == "regarder") afficher_description_salle();
	else if (commande == "sauvegarder") sauvegarder();
	else if (commande == "charger") charger();
	else if (commande == "utiliser") utiliser(nom);
	else std::cout << "Je ne connais pas la commande '" << commande << "'. Tapez 'aide' pour lire la liste des commandes.\n";
}
