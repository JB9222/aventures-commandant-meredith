#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <stdbool.h>
#include <conio.h>
#include <locale>
#include <iostream>
#include <sstream>
#include <vector>

extern int niveau;	   // Variable globale qui permet d'indiquer le niveau du jeu
extern int num_salle; // Variable globale qui permet d'indiquer le numéro de la salle

extern std::string mdp; // Pour quand il faut entrer des valeurs

extern std::vector<std::string> inventaire; // Vecteur personnifiant le contenu de l'inventaire
extern std::vector<std::string> objets_pris; // Vecteur contenant tous les objets déjà récupérés

extern int num_etage_spacerunner; // de -1 (pour le moteur supralumique) à 4 (la passerelle)

extern bool chocolat; // Au début du jeu, le héros a un chocolat dans son inventaire

extern bool acces_trone;	  // Au début du jeu, on ne peut pas accéder à la salle du trône
extern bool acces_cuisines;  // Au début du jeu, on ne peut pas accéder aux cuisines
extern bool acces_salle3;    // Au début du jeu, on ne peut pas accéder à la salle numéro 3 du niveau 2
extern bool acces_salle4;    // Au début du jeu, on ne peut pas accéder à la salle numéro 4 du niveau 2
extern bool acces_cuisines2; // Au début du jeu, on ne peut pas accéder aux cuisines (salle 15 du niveau 2)
extern bool acces_salle19;   // Au début du jeu, on ne peut pas accéder à la salle numéro 19 du niveau 2
extern bool acces_moteur;    // Au début du jeu, on ne peut pas accéder à la salle des machines
extern bool acces_femmes;    // Au début du jeu, on ne peut pas accéder à la salle d'eau des femmes

extern bool princesse;		 // Ce booléen permet d'indiquer si le joueur est allé parler à la Princesse Roryn ou pas
extern bool porte1_ouverte; // Ce booléen permet d'indiquer si le joueur est allé fouiller dans la salle de bains de la Princesse Roryn pas
extern bool porte2_ouverte; // Ce booléen permet d'indiquer si le joueur est allé fouiller dans la chambre de la Princesse Roryn ou pas

extern bool salle_d_eau; // Ce booléen permet d'indiquer si le joueur est entré dans la salle d'eau du Spacerunner
extern bool chat_parti; // Ce booléen permet d'indiquer si le joueur a fait fuir Félicie le chat
extern bool coffre_ouvert; // Ce booléen permet d'indiquer si le joueur a ouvert le coffre-fort dans l'infirmerie
extern bool couvercle_debloque;   // Ce booléen permet d'indiquer si le joueur a débloqué le couvercle
extern bool tube_change;          // Ce booléen permet d'indiquer si le joueur a changé le tube d'antimatière
extern bool compartiment_nettoye; // Ce booléen permet d'indiquer si le joueur a nettoyé le compartiment avec la serviette
extern bool moteur_repare;        // Ce booléen permet d'indiquer si le joueur a réparé le moteur ou pas
extern bool remonte_passerelle;   // Ce booléen permet d'indiquer si le joueur a remonté la nouvelle de la réparation du moteur sur la passerelle ou non
extern bool decollage_possible;   // Ce booléen permet d'indiquer si le joueur a donné à Detmer et van Houten les deux objets qu'ils réclamaient et que désormais plus rien ne s'oppose au décollage du Spacerunner

extern bool changement_niveau; // Ce booléen permet d'indiquer que le joueur est passé au niveau suivant (cela empêche un bug qui faisait exécuter automatiquement des commandes de la salle)
extern bool niveau1_fini;		// Ce booléen permet d'indiquer que le joueur a terminé le niveau 1
extern bool niveau2_fini;		// Ce booléen permet d'indiquer que le joueur a terminé le niveau 2

extern bool valeur_entree; // Pour le debuggage

extern bool jeu_fini; // Ce booléen permet d'indiquer si le joueur a terminé le jeu

