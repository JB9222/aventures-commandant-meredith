// Les Aventures du Commandant Meredith et de la Princesse d'Iota Mira
// Point d'entrée du jeu : affichage d'accueil, puis boucle de lecture des commandes.

#include "affichage.h"
#include "global.h"
#include "deplacements.h"
#include "parler.h"
#include "prendre.h"
#include "utiliser.h"
#include <clocale>
#include <sstream>
#include <windows.h>

void commandes(const std::string& commande, const std::string& nom)
{
	if (commande == "nord" || commande == "sud" || commande == "est" || commande == "ouest") deplacements(commande);
	else if (commande == "aide") afficher_aide();
	else if (commande == "examiner") afficher_examiner(nom);
	else if (commande == "inventaire") afficher_inventaire();
	else if (commande == "parler") parler();
	else if (commande == "prendre") prendre();
	else if (commande == "regarder") afficher_description_salle();
	else if (commande == "utiliser") utiliser(nom);
}

// Lit et exécute une commande. Renvoie false quand le joueur veut quitter.
bool entrer_commande()
{
	std::cout << "\n--> ";
	std::string ligne;
	if (!std::getline(std::cin, ligne)) return false; // Plus rien à lire (fenêtre fermée, Ctrl+Z...) : on quitte

	// La ligne se compose d'une commande, éventuellement suivie d'un nom d'objet
	std::istringstream mots(ligne);
	std::string commande, nom;
	mots >> commande >> nom;

	// La console n'accepte pas les accents : "cle1" devient "clé1"
	if (nom.rfind("cle", 0) == 0) nom.replace(0, 3, "clé");

	if (commande == "quitter") return false;
	if (!commande.empty()) commandes(commande, nom);
	return true;
}

int main()
{
	// Affiche le texte de la console en jaune (hommage à Star Wars)
	HANDLE std_output_handle = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO console_screen_buffer_info;
	if (GetConsoleScreenBufferInfo(std_output_handle, &console_screen_buffer_info))
	{
		WORD jaune = (console_screen_buffer_info.wAttributes & 0xF0) + (14 & 0x0F); // 14 : jaune
		SetConsoleTextAttribute(std_output_handle, jaune);
	}

	setlocale(LC_ALL, ".UTF8"); // Permet à la console d'afficher des caractères avec des accents

	// Message qui s'affiche au lancement du programme
	std::cout << "Bienvenue dans le jeu textuel 'Les Aventures du Commandant Meredith et de la Princesse d'Iota Mira'.\n";
	std::cout << "Ce jeu a été programmé et scénarisé par Jo.\n";
	std::cout << "Message du programmeur :\n'Ceci est le premier jeu que j'ai achevé. N'hésitez pas à me signaler les moindres bugs ou fautes d'orthographe ! Je prévois ensuite un projet beaucoup plus ambitieux...'\n\n";
	std::cout << "Attention : la console n'accepte que les commandes en minuscules et sans accents !\n\n";

	std::cout << "Voulez-vous lire l'introduction ? [oui/non]\n";
	std::string reponse;
	std::getline(std::cin, reponse);

	if (reponse == "oui") afficher_intro();
	else if (reponse == "non") std::cout << "Vous avez choisi de ne pas lire l'introduction.\n\n";
	else std::cout << "ERREUR. Je prends ça pour un 'non'...\n\n";

	afficher_description_salle();
	std::cout << "\nTapez 'aide' pour lire la liste des commandes.\n";

	while (entrer_commande() && !jeu_fini);

	if (jeu_fini)
	{
		std::cout << "\nFélicitations ! Vous avez gagné !\n";
		std::cout << "Merci beaucoup d'avoir joué !\n\n";
		std::cout << "Crédits :\n";
		std::cout << "- Scénario : Jo\n";
		std::cout << "- Programmation : Jo\n";
		std::cout << "- Testeurs : Papa et A.\n";
		std::cout << "- Logiciel utilisé : Microsoft Visual Studio 2022\n";
		std::cout << "À bientôt pour un nouveau jeu !\n\n";
		std::cout << "[Appuyez sur n'importe quelle touche du clavier pour quitter le jeu.]\n";
		std::cin.get();
	}
	return 0;
}
