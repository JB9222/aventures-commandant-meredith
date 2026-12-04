#pragma once

// Commandes 'sauvegarder' et 'charger' : la partie est enregistrée dans le fichier sauvegarde.txt.

// Une variable de l'état du jeu, avec le nom sous lequel elle est enregistrée.
// Chaque niveau liste ses variables dans un tableau (voir niveau1.cpp) :
// toute nouvelle variable d'état doit y être ajoutée, sinon elle ne sera pas sauvegardée.
struct VariableSauvegardee
{
	const char* nom;
	bool* oui_non = nullptr;
	int* nombre = nullptr;

	VariableSauvegardee(const char* nom, bool* variable) : nom(nom), oui_non(variable) {}
	VariableSauvegardee(const char* nom, int* variable) : nom(nom), nombre(variable) {}
};

void sauvegarder();
void charger();
