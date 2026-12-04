#include "saisie.h"
#include <iostream>
#include <iterator>
#include <windows.h>

// Met une lettre en minuscule et sans accent ('É' -> 'e')
static wchar_t simplifier(wchar_t c)
{
	static constexpr wchar_t avec_accent[] = L"àâäáãÀÂÄÁÃçÇéèêëÉÈÊËîïíìÎÏÍÌôöóòõÔÖÓÒÕùûüúÙÛÜÚÿŸñÑ";
	static constexpr wchar_t sans_accent[] = L"aaaaaaaaaacceeeeeeeeiiiiiiiioooooooooouuuuuuuuyynn";
	static_assert(std::size(avec_accent) == std::size(sans_accent));

	if (c >= L'A' && c <= L'Z') return c - L'A' + L'a';
	for (size_t i = 0; avec_accent[i]; i++)
		if (c == avec_accent[i]) return sans_accent[i];
	return c;
}

// Lit une ligne telle quelle, en UTF-16 pour garder les accents intacts
static bool lire_ligne_brute(std::wstring& ligne)
{
	ligne.clear();
	HANDLE entree = GetStdHandle(STD_INPUT_HANDLE);
	DWORD mode;
	if (GetConsoleMode(entree, &mode))
	{
		// Le joueur tape au clavier : la console Windows ne transmet bien les accents qu'en UTF-16
		wchar_t c;
		DWORD lus;
		while (ReadConsoleW(entree, &c, 1, &lus, nullptr) && lus == 1)
		{
			if (c == L'\n') return ligne.empty() || ligne[0] != L'\x1A'; // Ctrl+Z : plus rien à lire
			if (c != L'\r') ligne += c;
		}
		return false;
	}

	// L'entrée vient d'un fichier (les tests, par exemple) : du texte en UTF-8
	std::string octets;
	if (!std::getline(std::cin, octets)) return false;
	ligne.resize(MultiByteToWideChar(CP_UTF8, 0, octets.data(), (int)octets.size(), nullptr, 0));
	MultiByteToWideChar(CP_UTF8, 0, octets.data(), (int)octets.size(), ligne.data(), (int)ligne.size());
	return true;
}

bool lire_ligne(std::string& ligne)
{
	static bool fin = false; // Une fois la fin atteinte, on n'essaie plus de lire
	ligne.clear();
	std::wstring brute;
	if (fin || !lire_ligne_brute(brute))
	{
		fin = true;
		return false;
	}

	std::wstring simple;
	for (wchar_t c : brute)
		if (c != L'\r' && c != L'\xFEFF') simple += simplifier(c); // \xFEFF : marque invisible au début de certains fichiers

	ligne.resize(WideCharToMultiByte(CP_UTF8, 0, simple.data(), (int)simple.size(), nullptr, 0, nullptr, nullptr));
	WideCharToMultiByte(CP_UTF8, 0, simple.data(), (int)simple.size(), ligne.data(), (int)ligne.size(), nullptr, nullptr);
	return true;
}

std::string lire_reponse()
{
	std::string reponse;
	lire_ligne(reponse);
	return reponse;
}
