#include "systeme.h"
#include <iostream>

#ifdef CONSOLE_WINDOWS

#include <clocale>
#include <windows.h>

static WORD couleur_d_origine = 0;
static bool couleur_changee = false;

void preparer_console()
{
	HANDLE sortie = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO infos;
	if (GetConsoleScreenBufferInfo(sortie, &infos))
	{
		couleur_d_origine = infos.wAttributes;
		WORD jaune = (infos.wAttributes & 0xF0) | 14; // 14 : jaune, sur le même fond
		SetConsoleTextAttribute(sortie, jaune);
		couleur_changee = true;
	}
	setlocale(LC_ALL, ".UTF8"); // Le texte du jeu est en UTF-8 : affiche les accents correctement
}

void restaurer_console()
{
	if (couleur_changee) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), couleur_d_origine);
}

#else // Linux, Mac : un terminal qui comprend l'UTF-8 et les codes de couleur ANSI

#include <cstdio>
#if __has_include(<unistd.h>)
#include <unistd.h>
static bool est_un_terminal() { return isatty(fileno(stdout)); }
#else
static bool est_un_terminal() { return false; }
#endif

void preparer_console()
{
	if (est_un_terminal()) std::cout << "\033[93m"; // jaune
}

void restaurer_console()
{
	if (est_un_terminal()) std::cout << "\033[0m"; // couleur d'origine
}

#endif
