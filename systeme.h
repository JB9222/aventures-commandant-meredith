#pragma once

// Ce qui dépend du système (Windows, Linux ou Mac) est regroupé ici et dans saisie.cpp.

// Sous Windows, on utilise la console Windows. Pour tester la version Linux/Mac sous Windows,
// compiler avec /DSANS_WINDOWS.
#if defined(_WIN32) && !defined(SANS_WINDOWS)
#define CONSOLE_WINDOWS
#endif

// Au lancement : texte en jaune (hommage à Star Wars) et accents affichés correctement
void preparer_console();

// À la fin : remet la couleur d'origine
void restaurer_console();
