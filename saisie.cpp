#include "saisie.h"
#include "systeme.h"
#include <iostream>
#include <iterator>

#ifdef CONSOLE_WINDOWS
#include <windows.h>
#endif

// Met une lettre en minuscule et sans accent ('É' -> 'e')
static char32_t simplifier(char32_t c)
{
	static constexpr char32_t avec_accent[] = U"àâäáãÀÂÄÁÃçÇéèêëÉÈÊËîïíìÎÏÍÌôöóòõÔÖÓÒÕùûüúÙÛÜÚÿŸñÑ";
	static constexpr char32_t sans_accent[] = U"aaaaaaaaaacceeeeeeeeiiiiiiiioooooooooouuuuuuuuyynn";
	static_assert(std::size(avec_accent) == std::size(sans_accent));

	if (c >= U'A' && c <= U'Z') return c - U'A' + U'a';
	for (size_t i = 0; avec_accent[i]; i++)
		if (c == avec_accent[i]) return sans_accent[i];
	return c;
}

// Le texte UTF-8 (une suite d'octets) devient une suite de caractères
static std::u32string decoder_utf8(const std::string& octets)
{
	std::u32string texte;
	for (size_t i = 0; i < octets.size();)
	{
		unsigned char premier = octets[i++];
		int suite = premier >= 0xF0 ? 3 : premier >= 0xE0 ? 2 : premier >= 0xC0 ? 1 : 0; // nombre d'octets qui suivent
		char32_t c = suite == 0 ? premier : premier & (0x3F >> suite);
		for (int k = 0; k < suite && i < octets.size(); k++) c = (c << 6) | (octets[i++] & 0x3F);
		texte += c;
	}
	return texte;
}

// Et inversement
static std::string encoder_utf8(const std::u32string& texte)
{
	std::string octets;
	for (char32_t c : texte)
	{
		if (c < 0x80) octets += char(c);
		else
		{
			static const unsigned char premier_octet[] = { 0, 0xC0, 0xE0, 0xF0 }; // 110xxxxx, 1110xxxx ou 11110xxx
			int suite = c < 0x800 ? 1 : c < 0x10000 ? 2 : 3;
			octets += char(premier_octet[suite] | (c >> (6 * suite)));
			for (int k = suite - 1; k >= 0; k--) octets += char(0x80 | ((c >> (6 * k)) & 0x3F));
		}
	}
	return octets;
}

// Lit une ligne telle quelle
static bool lire_ligne_brute(std::u32string& ligne)
{
	ligne.clear();
#ifdef CONSOLE_WINDOWS
	HANDLE entree = GetStdHandle(STD_INPUT_HANDLE);
	DWORD mode;
	if (GetConsoleMode(entree, &mode))
	{
		// Le joueur tape au clavier : la console Windows ne transmet bien les accents qu'en UTF-16
		wchar_t c;
		DWORD lus;
		char32_t demi = 0; // première moitié d'un caractère codé sur deux wchar_t (un émoji, par exemple)
		while (ReadConsoleW(entree, &c, 1, &lus, nullptr) && lus == 1)
		{
			if (c == L'\n') return ligne.empty() || ligne[0] != U'\x1A'; // Ctrl+Z : plus rien à lire
			if (c >= 0xD800 && c < 0xDC00) demi = c;
			else if (c >= 0xDC00 && c < 0xE000) ligne += 0x10000 + ((demi - 0xD800) << 10) + (c - 0xDC00);
			else if (c != L'\r') ligne += c;
		}
		return false;
	}
#endif
	// Un terminal Linux ou Mac, ou un fichier (les tests, par exemple) : du texte en UTF-8
	std::string octets;
	if (!std::getline(std::cin, octets)) return false;
	ligne = decoder_utf8(octets);
	return true;
}

bool lire_ligne(std::string& ligne)
{
	static bool fin = false; // Une fois la fin atteinte, on n'essaie plus de lire
	ligne.clear();
	std::u32string brute;
	if (fin || !lire_ligne_brute(brute))
	{
		fin = true;
		return false;
	}

	std::u32string simple;
	for (char32_t c : brute)
		if (c != U'\r' && c != U'\xFEFF') simple += simplifier(c); // \xFEFF : marque invisible au début de certains fichiers
	ligne = encoder_utf8(simple);
	return true;
}

std::string lire_reponse()
{
	std::string reponse;
	lire_ligne(reponse);
	return reponse;
}
