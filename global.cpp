#include "global.h"

extern int niveau = 1;	   // Variable globale qui permet d'indiquer le niveau du jeu
extern int num_salle = 0; // Variable globale qui permet d'indiquer le numéro de la salle

extern std::string mdp = ""; // Pour quand il faut entrer des valeurs

extern std::vector<std::string> inventaire = { "chocolat" }; // Vecteur personnifiant le contenu de l'inventaire
extern std::vector<std::string> objets_pris = {}; // Vecteur contenant tous les objets déjà récupérés

extern int num_etage_spacerunner = 4; // de -1 (pour le moteur supralumique) à 4 (la passerelle)

extern bool acces_trone = false;	  // Au début du jeu, on ne peut pas accéder à la salle du trône
extern bool acces_cuisines = false;  // Au début du jeu, on ne peut pas accéder aux cuisines
extern bool acces_salle3 = false;    // Au début du jeu, on ne peut pas accéder à la salle numéro 3 du niveau 2
extern bool acces_salle4 = false;    // Au début du jeu, on ne peut pas accéder à la salle numéro 4 du niveau 2
extern bool acces_cuisines2 = false; // Au début du jeu, on ne peut pas accéder aux cuisines (salle 15 du niveau 2)
extern bool acces_salle19 = false;   // Au début du jeu, on ne peut pas accéder à la salle numéro 19 du niveau 2
extern bool acces_moteur = false;    // Au début du jeu, on ne peut pas accéder à la salle des machines
extern bool acces_femmes = false;    // Au début du jeu, on ne peut pas accéder à la salle d'eau des femmes

extern bool princesse = false;		 // Ce booléen permet d'indiquer si le joueur est allé parler à la Princesse Roryn ou pas
extern bool porte1_ouverte = false; // Ce booléen permet d'indiquer si le joueur est allé fouiller dans la salle de bains de la Princesse Roryn pas
extern bool porte2_ouverte = false; // Ce booléen permet d'indiquer si le joueur est allé fouiller dans la chambre de la Princesse Roryn ou pas

extern bool salle_d_eau = false; // Ce booléen permet d'indiquer si le joueur est entré dans la salle d'eau du Spacerunner
extern bool chat_parti = false; // Ce booléen permet d'indiquer si le joueur a fait fuir Félicie le chat
extern bool coffre_ouvert = false; // Ce booléen permet d'indiquer si le joueur a ouvert le coffre-fort dans l'infirmerie
extern bool couvercle_debloque = false;   // Ce booléen permet d'indiquer si le joueur a débloqué le couvercle
extern bool tube_change = false;          // Ce booléen permet d'indiquer si le joueur a changé le tube d'antimatière
extern bool compartiment_nettoye = false; // Ce booléen permet d'indiquer si le joueur a nettoyé le compartiment avec la serviette
extern bool moteur_repare = false;        // Ce booléen permet d'indiquer si le joueur a réparé le moteur ou pas
extern bool remonte_passerelle = false;   // Ce booléen permet d'indiquer si le joueur a remonté la nouvelle de la réparation du moteur sur la passerelle ou non
extern bool decollage_possible = false;   // Ce booléen permet d'indiquer si le joueur a donné à Detmer et van Houten les deux objets qu'ils réclamaient et que désormais plus rien ne s'oppose au décollage du Spacerunner

extern bool changement_niveau = false; // Ce booléen permet d'indiquer que le joueur est passé au niveau suivant (cela empêche un bug qui faisait exécuter automatiquement des commandes de la salle)
extern bool niveau1_fini = false;		// Ce booléen permet d'indiquer que le joueur a terminé le niveau 1
extern bool niveau2_fini = false;		// Ce booléen permet d'indiquer que le joueur a terminé le niveau 2

extern bool valeur_entree = false; // Pour le debuggage

extern bool jeu_fini = false; // Ce booléen permet d'indiquer si le joueur a terminé le jeu

