// TextAdventure2.0.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "affichage.h"
#include "global.h"
#include "deplacements.h"
#include "parler.h"
#include "prendre.h"
#include "utiliser.h"
#include <algorithm>
#include <windows.h>

std::string ligne;

void commandes(std::string commande, std::string nom)
{
	if (commande == "nord" || commande == "sud" || commande == "est" || commande == "ouest") deplacements(commande);
	else if (commande == "aide") afficher_aide();
	else if (commande == "examiner") afficher_examiner(nom);
	else if (commande == "inventaire") afficher_inventaire(nom);
	else if (commande == "parler") parler();
	else if (commande == "prendre") prendre();
	else if (commande == "regarder") afficher_description_salle();
	else if (commande == "utiliser") utiliser(nom);
	valeur_entree = false;
	changement_niveau = false;
}

int entrer_commande()
{
	std::cout << "\n--> ";
	if (!std::getline(std::cin, ligne)) return 0; // Plus rien à lire (fenêtre fermée, Ctrl+Z...) : on quitte

	std::string commande = ligne;
	std::string nom;

	char separateur[] = " ";
	char* token_commande = strtok(&commande[0], separateur);
	char* token_nom = strtok(NULL, separateur);

	if (token_nom != NULL)
	{
		commande = token_commande;
		nom = token_nom;

		// Pour corriger un bug de compréhension du caractère "é"
		// (seulement pour les mots qui commencent par "cle", sinon "couvercle" devenait "clévercle")
		if (nom.rfind("cle", 0) == 0) nom.replace(0, 3, "clé");
	}

	if (!commande.empty())
	{
		if (commande == "quitter") return 0;
		commandes(commande, nom);
	}
	return 1;
}

int main(void)
{
	// Fonction qui permet d'afficher le texte de la console en jaune (hommage à Star Wars)
	HANDLE std_output_handle = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO console_screen_buffer_info;
	if (GetConsoleScreenBufferInfo(std_output_handle, &console_screen_buffer_info))
	{
		WORD jaune = (console_screen_buffer_info.wAttributes & 0xF0) + (14 & 0x0F); // 14 : jaune
		SetConsoleTextAttribute(std_output_handle, jaune);
	}

	setlocale(LC_ALL, ".UTF8"); // Fonction qui permet à la console d'afficher des caractères avec des accents

	// Message qui s'affiche au lancement du programme
	std::cout << "Bienvenue dans le jeu textuel 'Les Aventures du Commandant Meredith et de la Princesse d'Iota Mira'.\n";
	std::cout << "Ce jeu a été programmé et scénarisé par Jo.\n";
	std::cout << "Message du programmeur :\n'Ceci est le premier jeu que j'ai achevé. N'hésitez pas à me signaler les moindres bugs ou fautes d'orthographe ! Je prévois ensuite un projet beaucoup plus ambitieux...'\n\n";
	std::cout << "Attention : la console n'accepte que les commandes en minuscules et sans accents !\n\n";

	std::cout << "Voulez-vous lire l'introduction ? [oui/non]\n";
	std::getline(std::cin, mdp);

	if (mdp == "oui") afficher_intro();
	else if (mdp == "non") std::cout << "Vous avez choisi de ne pas lire l'introduction.\n\n";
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

// Exécuter le programme : Ctrl+F5 ou menu Déboguer > Exécuter sans débogage
// Déboguer le programme : F5 ou menu Déboguer > Démarrer le débogage

// Astuces pour bien démarrer : 
//   1. Utilisez la fenêtre Explorateur de solutions pour ajouter des fichiers et les gérer.
//   2. Utilisez la fenêtre Team Explorer pour vous connecter au contrôle de code source.
//   3. Utilisez la fenêtre Sortie pour voir la sortie de la génération et d'autres messages.
//   4. Utilisez la fenêtre Liste d'erreurs pour voir les erreurs.
//   5. Accédez à Projet > Ajouter un nouvel élément pour créer des fichiers de code, ou à Projet > Ajouter un élément existant pour ajouter des fichiers de code existants au projet.
//   6. Pour rouvrir ce projet plus tard, accédez à Fichier > Ouvrir > Projet et sélectionnez le fichier .sln.
