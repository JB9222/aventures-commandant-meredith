#include "affichage.h"
#include "commandes.h"
#include "global.h"
#include "niveau2.h"

// Niveau 2 : le Spacerunner.
// Chaque salle regroupe sa description, ses sorties, et ce qu'on peut y prendre, y dire et y utiliser.

namespace niveau2
{

// ============================================================
// L'état du niveau 2
// ============================================================

static int etage_ascenseur = 4; // de -1 (la salle des machines) à 4 (la passerelle)

// Les portes fermées au début du niveau
static bool acces_salle_de_vie_officiers = false; // clé 2
static bool acces_chambre_wong = false;           // clé 3
static bool acces_salle_d_eau_femmes = false;     // clé 4
static bool acces_infirmerie = false;             // clé 1
static bool acces_cuisines = false;               // pied-de-biche
static bool acces_salle_des_machines = false;     // mot de passe

static bool salle_d_eau_visitee = false;  // Le joueur est-il entré dans la salle d'eau ? (Sugar lui donne alors la clé 4)
static bool chat_parti = false;           // Le joueur a-t-il fait fuir Félicie le chat ?
static bool coffre_ouvert = false;        // Le joueur a-t-il ouvert le coffre-fort de l'infirmerie ?

// La réparation du moteur, étape par étape
static bool couvercle_debloque = false;   // Le couvercle a-t-il été débloqué au pied-de-biche ?
static bool tube_change = false;          // Le tube d'antimatière a-t-il été changé ?
static bool compartiment_nettoye = false; // Le compartiment a-t-il été nettoyé avec la serviette ?
static bool moteur_repare = false;        // Le couvercle a-t-il été remis en place ?

static bool remonte_passerelle = false;   // Le joueur a-t-il annoncé la réparation du moteur sur la passerelle ?
static bool decollage_possible = false;   // Plus rien ne s'oppose au décollage : il suffit de parler au pilote

// ============================================================
// Fonctions utilisées par plusieurs salles
// ============================================================

static void arme()
{
	std::cout << "Vous vous dites que vous feriez mieux de vous procurer une arme avant de décoller afin de pouvoir affronter le ravisseur de Roryn.\n";
}

bool carte_et_potion_donnees()
{
	return deja_utilise("carte") && deja_utilise("potion");
}

// Appelé après avoir donné la carte ou la potion sur la passerelle, et après avoir pris le pistolet
static void verifier_decollage()
{
	if (carte_et_potion_donnees())
	{
		if (deja_pris("pistolet"))
		{
			std::cout << "Le Spacerunner peut (enfin) décoller. Parlez au pilote pour enclencher la procédure.\n";
			decollage_possible = true;
		}
		else arme();
	}
}

// Les salles en cul-de-sac : une seule sortie, qui ramène à la salle 'retour'
static void sortie_unique(const std::string& direction, const std::string& sortie, const char* message, int retour, const char* message_erreur)
{
	if (direction == sortie)
	{
		std::cout << message;
		changer_salle(retour);
	}
	else std::cout << message_erreur;
}

// ============================================================
// La passerelle (point de départ, et décollage à la fin du niveau)
// ============================================================

static void passerelle_decrire()
{
	std::cout << "Vous êtes sur la passerelle du Spacerunner.\n";
	std::cout << "La salle vous paraît très vide.\n";
	std::cout << "Le Lieutenant Detmer est assis en face de l'interface de pilotage au bout de la passerelle. Le Lieutenant Commandeur van Houten\nconsulte son tableau de bord tout près de vous tandis que le Professeur Callahan ";
	std::cout << "fait les cent pas.\n";
	std::cout << "Pour quitter la pièce, prenez l'ascenseur au sud.\n";
}

static void passerelle_aller(const std::string& direction)
{
	if (direction == "sud")
	{
		std::cout << "Vous pénétrez dans l'ascenseur...\n\n";
		changer_salle(ASCENSEUR);
	}
	else std::cout << "Il n'y a pas de porte dans cette direction. Pour sortir, prenez l'ascenseur au sud.\n";
}

// L'équipage apprend que le moteur est réparé
static void moteur()
{
	std::cout << "Vous annoncez à votre équipage que vous avez réparé le moteur.\n";
	std::cout << "- Nous pouvons donc décoller ? demande Callahan Jr.\n";
	std::cout << "- Nous décollons maintenant, Professeur. Lieutenant Detmer, enclenchez la procédure de décollage. Attachez tous vos ceintures.\n";
	std::cout << "- Attendez ! s'écrient vos deux officiers.\n";
	std::cout << "- J'ai besoin de la carte holographique pour me repérer dans l'espace. C'est difficile quand Amelia n'est pas là... dit le Lieutenant Detmer\n";
	std::cout << "- Je suis à court de potion de Mère-Nature, Commandant ! Il me faut de nouvelles réserves. On ne sait jamais !\n";
	std::cout << "- Je peux aller chercher la carte tout de suite, mais je ne connais pas tous les ingrédients de la potion...\n";
	std::cout << "Le Professeur Callahan vous fait signe de venir le voir.\n";
	remonte_passerelle = true;
}

static void parler_a_sugar()
{
	if (decollage_possible) std::cout << "- Vous devriez donner vos ordres au Lieutenant Detmer, Commandant.\n";
	else if (moteur_repare)
	{
		if (remonte_passerelle)
		{
			if (deja_utilise("potion")) std::cout << "- J'ai ma potion, Commandant, mais je sens qu'il nous manque encore des choses...\n";
			else std::cout << "- Commandant, je ne peux pas partir sans ma potion...\n";
		}
		else moteur();
	}
	else if (salle_d_eau_visitee)
	{
		if (deja_pris("clé4"))
		{
			std::cout << "- Je vous ai déjà donné la clé, Commandant ! dit votre Numéro Deux avec un regard perplexe\n";
			std::cout << "- Je sais. Je voulais juste que vous me fassiez un rapport de la situation.\n";
			std::cout << "- L'état du moteur supralumique n'a pas changé, Commandant.\n";
		}
		else
		{
			std::cout << "- Lieutenant Commandeur, j'aimerais que vous me donniez la clé des douches des femmes.\n";
			std::cout << "- Puis-je savoir pourquoi, Commandant ? répond Sugar avec un regard soupçonneux\n";
			std::cout << "- Je cherche quelque chose et quand je ne sais pas où c'est, je commence toujours par les endroits les plus incongrus.\n";
			std::cout << "- Très bien, voici la clé. Mais rendez-la moi dès que vous n'en aurez plus besoin.\n";
			std::cout << "Vous recevez la clé '4' !\n";
			ramasser("clé4");
		}
	}
	else
	{
		std::cout << "- Van Houten, quelle est la situation ?\n";
		std::cout << "- Il y a une avarie dans le moteur supralumique, Commandant.\n";
		std::cout << "- C'est très embêtant. L'Ingénieur Wong est en permission à Vénusia, je vais donc devoir réparer le moteur moi-même. Contactez-moi si la situation évolue.\n";
		std::cout << "- À vos ordres, Commandant. Je reste à mon poste.\n";
	}
}

// Le décollage : fin du niveau 2
static void decollage()
{
	std::cout << "Vous prenez place sur votre siège au centre de la passerelle. Vous attachez votre ceinture de sécurité et un tableau de bord s'allume et se positionne en face de vous.\n";
	std::cout << "- Tout le monde, attachez vos ceintures. Lieutenant Detmer, enclenchez la phase de décollage.\n";
	std::cout << "- Bien reçu, Commandant.\n";
	std::cout << "Vous entendez le moteur classique se mettre en marche. Vous ouvrez une communication radio avec le spatioport.\n";
	std::cout << "- Spacerunner à Tour de contrôle Alpha. Nous demandons l'autorisation de décoller.\n";
	std::cout << "- Ici Tour de contrôle Alpha. Qui est à l'appareil ?\n";
	std::cout << "- Ici le Commandant Lance Meredith du Spacerunner. Numéro d'immatriculation : OPU-TNG-2187.\n";
	std::cout << "- Laissez-moi vérifier... Le numéro est valide, Commandant Meredith. Vous pouvez décoller. Mais pour des raisons de sécurité, vous devez fournir un motif de départ.\n";
	std::cout << "- La Princesse a été enlevée ! Mais je vous en supplie, n'en parlez à personne ! Il ne faut surtout pas que les convives paniquent !\n";
	std::cout << "- Oh Ciel ! Comment est-ce possible ?\n";
	std::cout << "- Quelqu'un s'est introduit dans le palais et a neutralisé son garde du corps.\n";
	std::cout << "- Très bien, Commandant Meredith. Votre histoire est crédible. Votre départ a été enregistré comme étant un 'imprévu urgent'. Mais soyez de retour avant minuit, sinon je serai obligé de le signaler aux autorités.\n";
	std::cout << "- Merci, Monsieur.\n";
	std::cout << "La communication cesse. Sur votre tableau de bord s'affiche le message 'DÉPART AUTORISÉ'.\n";
	std::cout << "- Detmer, mettez le vaisseau en orbite autour de la planète.\n";
	std::cout << "Le Spacerunner décolle et votre pilote expérimenté suit vos ordres.\n";
	std::cout << "- Van Houten, désactivez le moteur classique et démarrez le moteur supralumique à la puissance maximale.\n";
	std::cout << "- C'est fait, Commandant.\n";
	std::cout << "- Detmer, dirigez le vaisseau vers les coordonnées du système stellaire Scaroid. Van Houten, à mon signal, enclenchez un saut supralumique.\n";
	std::cout << "Dès que le vaisseau est en position, vous prenez une grande inspiration, pensez à Roryn et dites fermement :\n";
	std::cout << "- Maintenant.\n";
	std::cout << "En un éclair, vous êtes projeté contre le dos de votre siège et le Spacerunner quitte le système Iota Mira à toute allure.\n";

	niveau = 3;
	num_salle = 0;
	afficher_intro_niveau3();
	// Le niveau 3 n'est pas encore écrit : le jeu se termine ici pour l'instant.
	// Quand il le sera, remplacer la ligne suivante par afficher_description_salle();
	jeu_fini = true;
}

static void parler_a_brody()
{
	if (decollage_possible) decollage();
	else if (moteur_repare)
	{
		if (remonte_passerelle)
		{
			if (deja_utilise("carte")) std::cout << "- Merci pour la carte, Commandant !\n";
			else std::cout << "- Commandant, il faut absolument que vous m'ameniez la carte !\n";
		}
		else moteur();
	}
	else std::cout << "- Commandant, si nous nous dirigeons vers le système Scaroid en vitesse classique, nous mettrons plus de 70 ans pour y arriver...\n";
}

static void parler_a_corbin()
{
	if (decollage_possible) std::cout << "- Je ne suis pas un pilote, Commandant.\n";
	else if (moteur_repare)
	{
		if (!remonte_passerelle) moteur();
		else if (possede("liste"))
		{
			std::cout << "- Je vous ai déjà donné la liste des ingrédients, Commandant.\n";
			std::cout << "- Oui, Professeur. Mais je ne me souviens plus ce que je dois faire une fois que je les aurai trouvés.\n";
			std::cout << "- Réchauffez-les dans un récipient.\n";
			std::cout << "- Merci, Professeur.\n";
		}
		else
		{
			std::cout << "Callahan vous passe une note et un récipient.\n";
			std::cout << "- Voici la liste des ingrédients de la potion de Mère-Nature. Réchauffez le tout dans ce bol.\n";
			std::cout << "- Merci Professeur. Mais ceci n'est pas une liste ! On dirait un conte pour enfants !\n";
			std::cout << "- C'est parce que la potion est mortelle à forte dose, y compris pour les Bételgeusiens, et la recette ne doit pas tomber dans les mains de personnes mal intentionnées.\n";
			std::cout << "- Très bien Professeur.\n";
			ramasser("liste");
			ramasser("bol");
		}
	}
	else std::cout << "- Je crains que je ne puisse pas vous aider, Commandant. L'ingénierie n'est pas mon domaine de compétence.\n";
}

static void passerelle_parler()
{
	std::cout << "À qui voulez-vous parler ? [Sugar/Brody/Corbin]\n";
	std::string personne;
	std::getline(std::cin, personne);
	if (personne == "Sugar") parler_a_sugar();
	else if (personne == "Brody") parler_a_brody();
	else if (personne == "Corbin") parler_a_corbin();
	else std::cout << "Il n'y a pas de '" << personne << "' ici !\n";
}

static bool passerelle_utiliser(const std::string& objet)
{
	if (objet == "carte" && moteur_repare)
	{
		std::cout << "Vous donnez la carte au Lieutenant Brody Detmer.\n";
		std::cout << "- Merci, Commandant ! Nous pouvons partir.\n";
		retirer(objet);
		verifier_decollage();
	}
	else if (objet == "potion")
	{
		std::cout << "Vous donnez le bol de potion à votre Officier en Second.\n";
		std::cout << "- Merci, Commandant ! Me voilà rassurée !\n";
		retirer(objet);
		verifier_decollage();
	}
	else return false;
	return true;
}

static const Salle passerelle = {
	.decrire = passerelle_decrire,
	.aller = passerelle_aller,
	.parler = passerelle_parler,
	.utiliser = passerelle_utiliser,
};

// ============================================================
// L'ascenseur (dessert les étages -1 à 4)
// ============================================================

// Déplace l'ascenseur à l'étage demandé
static void ascenseur(const std::string& reponse)
{
	int etage = -2; // reste invalide si le joueur tape autre chose qu'un nombre
	try { etage = std::stoi(reponse); }
	catch (const std::exception&) {}

	if (etage < -1 || etage > 4) std::cout << "Cet étage n'existe pas ! (Entrer la commande 'regarder' pour recommencer)\n";
	else if (etage == etage_ascenseur) std::cout << "Vous êtes à cet étage ! (Entrer la commande 'regarder' pour recommencer)\n";
	else
	{
		etage_ascenseur = etage;
		std::cout << "L'ascenseur démarre...\nVous êtes arrivé à l'étage " << etage_ascenseur;
	}
}

static void ascenseur_decrire()
{
	std::cout << "Vous êtes dans l'ascenseur.\n";
	std::cout << "Vous êtes à l'étage " << etage_ascenseur;
	std::cout << ".\nÀ quel étage voulez-vous vous rendre ? [-1/0/1/2/3/4]\n";
	std::string etage;
	std::getline(std::cin, etage);
	ascenseur(etage);
}

static void ascenseur_aller(const std::string& direction)
{
	if (direction != "nord")
	{
		std::cout << "La sortie est au nord.\n";
		return;
	}

	if (etage_ascenseur == 4)
	{
		std::cout << "Vous êtes à l'étage 4. Vous entrez dans la passerelle...\n";
		changer_salle(PASSERELLE);
	}
	else if (etage_ascenseur >= 0)
	{
		static const NumSalle couloirs[] = { COULOIR_ETAGE0, COULOIR_ETAGE1, COULOIR_ETAGE2, COULOIR_ETAGE3 };
		std::cout << "Vous êtes à l'étage " << etage_ascenseur << ". Vous sortez dans un couloir...\n";
		changer_salle(couloirs[etage_ascenseur]);
	}
	else if (acces_salle_des_machines)
	{
		std::cout << "Vous êtes à l'étage -1. Vous entrez dans la salle des machines.\n";
		changer_salle(SALLE_DES_MACHINES);
	}
	else
	{
		std::cout << "VEUILLEZ DIRE LE MOT DE PASSE...\n";
		std::string mdp;
		std::getline(std::cin, mdp);
		if (mdp == "alphabetatango")
		{
			std::cout << "MOT DE PASSE CORRECT. ACCÈS AUTORISÉ.\n\n";
			acces_salle_des_machines = true;
		}
		else std::cout << "MOT DE PASSE INCORRECT. ACCÈS REFUSÉ.\n";
	}
}

static void ascenseur_parler()
{
	std::cout << "Il n'y a personne dans la cabine d'ascenseur !\n";
}

static const Salle ascenseur_salle = {
	.decrire = ascenseur_decrire,
	.aller = ascenseur_aller,
	.parler = ascenseur_parler,
};

// ============================================================
// Étage 3 : le couloir du quartier des officiers (on y trouve la clé 1)
// ============================================================

static void couloir_etage3_decrire()
{
	std::cout << "Vous êtes dans le couloir de l'étage 3.\n";
	std::cout << "Une plaque en métal sur le mur au nord indique : 'QUARTIER DES OFFICIERS'.\n";
	std::cout << "Il y a deux portes à l'ouest et à l'est.\n";
	if (!deja_pris("clé1")) std::cout << "Vous distinguez un carré de métal sur le sol.\n";
}

static void couloir_etage3_aller(const std::string& direction)
{
	if (direction == "nord") std::cout << "Il n'y a pas de porte dans cette direction.\n";
	else if (direction == "sud")
	{
		std::cout << "Vous pénétrez dans l'ascenseur...\n\n";
		changer_salle(ASCENSEUR);
	}
	else if (direction == "ouest")
	{
		if (!acces_salle_de_vie_officiers) std::cout << "La porte est verrouillée.\n";
		else
		{
			std::cout << "Vous prenez la porte ouest...\n";
			changer_salle(SALLE_DE_VIE_OFFICIERS);
		}
	}
	else
	{
		std::cout << "Vous prenez la porte est...\n";
		changer_salle(SALLE_DE_VIE_LIEUTENANTS);
	}
}

static void couloir_etage3_prendre()
{
	if (deja_pris("clé1")) prendre_default();
	else
	{
		std::cout << "Vous trouvez une clé magnétique avec un '1' marqué dessus.\n";
		ramasser("clé1");
	}
}

static bool couloir_etage3_utiliser(const std::string& objet)
{
	if (objet != "clé2") return false;
	std::cout << "Vous insérez la clé magnétique dans une fente située à côté de la porte.\n";
	retirer(objet);
	acces_salle_de_vie_officiers = true;
	return true;
}

static const Salle couloir_etage3 = {
	.decrire = couloir_etage3_decrire,
	.aller = couloir_etage3_aller,
	.prendre = couloir_etage3_prendre,
	.utiliser = couloir_etage3_utiliser,
};

// ============================================================
// Étage 3 : la salle de vie des officiers (fermée par la clé 2)
// ============================================================

static void salle_de_vie_officiers_decrire()
{
	std::cout << "Vous êtes dans une salle de vie. Des portes se trouvent dans toutes les directions.\n";
	std::cout << "Dans cette pièce se trouvent quelques modules de loisirs.\n";
	std::cout << "La porte sud est celle de votre chambre. Les portes nord et ouest mènent vers les chambres de Wong et van Houten, respectivement.\n";
}

static void salle_de_vie_officiers_aller(const std::string& direction)
{
	if (direction == "nord")
	{
		if (acces_chambre_wong)
		{
			std::cout << "Vous pénétrez dans une chambre...\n";
			changer_salle(CHAMBRE_WONG);
		}
		else std::cout << "La porte est verrouillée.\n";
	}
	else if (direction == "sud")
	{
		std::cout << "Vous pénétrez dans une chambre...\n";
		changer_salle(CHAMBRE_MEREDITH);
	}
	else if (direction == "ouest")
	{
		std::cout << "Vous pénétrez dans une chambre...\n";
		changer_salle(CHAMBRE_VAN_HOUTEN);
	}
	else
	{
		std::cout << "Vous sortez de la pièce...\n";
		changer_salle(COULOIR_ETAGE3);
	}
}

static bool salle_de_vie_officiers_utiliser(const std::string& objet)
{
	if (objet != "clé3") return false;
	std::cout << "Vous insérez la clé magnétique dans une fente située à côté de la porte nord.\n";
	retirer(objet);
	acces_chambre_wong = true;
	return true;
}

static const Salle salle_de_vie_officiers = {
	.decrire = salle_de_vie_officiers_decrire,
	.aller = salle_de_vie_officiers_aller,
	.utiliser = salle_de_vie_officiers_utiliser,
};

// ============================================================
// Étage 3 : la chambre de Wong (fermée par la clé 3, on y trouve le tube d'antimatière)
// ============================================================

static void chambre_wong_decrire()
{
	std::cout << "Vous êtes dans la chambre du Lieutenant Benjamin Wong.\n";
	std::cout << "La pièce est dans un grand désordre...\n";
	if (!deja_pris("tube"))
	{
		std::cout << "Vous repérez près de sa couchette un tube d'antimatière en verre transparent.\n";
		std::cout << "Vous prenez note de le sanctionner pour non-respect des consignes de sécurité dès son retour de permission, mais vous vous dites\naussi que ce tube de rechange peut servir.\n";
	}
}

static void chambre_wong_aller(const std::string& direction)
{
	sortie_unique(direction, "sud", "Vous quittez la pièce...\n", SALLE_DE_VIE_OFFICIERS, "Vous ne pouvez pas sortir par là !\n");
}

static void chambre_wong_prendre()
{
	if (deja_pris("tube")) prendre_default();
	else
	{
		std::cout << "Vous prenez délicatement le tube d'antimatière.\n";
		ramasser("tube");
	}
}

static const Salle chambre_wong = {
	.decrire = chambre_wong_decrire,
	.aller = chambre_wong_aller,
	.prendre = chambre_wong_prendre,
};

// ============================================================
// Étage 3 : la chambre de van Houten (on y trouve la poudre et les feuilles)
// ============================================================

static void chambre_van_houten_decrire()
{
	std::cout << "Vous êtes dans la chambre du Lieutenant Commandeur Sugar van Houten. C'est très bien rangé, comme d'habitude.\n";
	std::cout << "La pièce est remplie d'effets personnels caractéristiques des habitants de la planète Bételgeuse-1.\n";
	if (!deja_pris("poudre") && !deja_pris("feuilles")) std::cout << "Sur une étagère se trouvent les ingrédients nécessaires à la concoction d'une substance que les Bételgeusiens consomment souvent : la\npotion de Mère-Nature.\n";
}

static void chambre_van_houten_aller(const std::string& direction)
{
	sortie_unique(direction, "est", "Vous quittez la pièce...\n", SALLE_DE_VIE_OFFICIERS, "Vous ne pouvez pas sortir par là !\n");
}

static void chambre_van_houten_prendre()
{
	if (!deja_pris("poudre") && !deja_pris("feuilles"))
	{
		std::cout << "Vous prenez de la poudre et des feuilles sur l'étagère.\n";
		ramasser("poudre");
		ramasser("feuilles");
	}
	else prendre_default();
}

static const Salle chambre_van_houten = {
	.decrire = chambre_van_houten_decrire,
	.aller = chambre_van_houten_aller,
	.prendre = chambre_van_houten_prendre,
};

// ============================================================
// Étage 3 : la chambre de Meredith (on y trouve la note 1)
// ============================================================

static void chambre_meredith_decrire()
{
	std::cout << "Vous êtes dans votre chambre !\n";
	std::cout << "Des insignes sont disposés sur une étagère. Des classeurs contenant des fichiers importants se trouvent dans une commode.\n";
	std::cout << "Une photo dédicacée de la princesse Roryn est posée sur votre bureau. Vous la regardez tristement.\n";
}

static void chambre_meredith_aller(const std::string& direction)
{
	sortie_unique(direction, "nord", "Vous quittez la pièce...\n", SALLE_DE_VIE_OFFICIERS, "Vous ne pouvez pas sortir par là !\n");
}

static void chambre_meredith_prendre()
{
	if (possede("note1")) prendre_default();
	else
	{
		std::cout << "Une petite note écrite de votre main vous intrigue. Vous la saisissez.\n";
		ramasser("note1");
	}
}

static const Salle chambre_meredith = {
	.decrire = chambre_meredith_decrire,
	.aller = chambre_meredith_aller,
	.prendre = chambre_meredith_prendre,
};

// ============================================================
// Étage 3 : la salle de vie des lieutenants
// ============================================================

static void salle_de_vie_lieutenants_decrire()
{
	std::cout << "Vous êtes dans une salle de vie. Des portes se trouvent dans toutes les directions.\n";
	std::cout << "Dans cette pièce se trouvent une table de poker et un placard rempli de spiritueux.\n";
	std::cout << "Les portes nord, sud et est mènent aux chambres de Detmer, Lawrence et Brett, respectivement.\n";
}

static void salle_de_vie_lieutenants_aller(const std::string& direction)
{
	if (direction == "nord")
	{
		std::cout << "Vous pénétrez dans une chambre...\n";
		changer_salle(BUREAU_DETMER);
	}
	else if (direction == "sud")
	{
		std::cout << "Vous pénétrez dans une chambre...\n";
		changer_salle(BUREAU_LAWRENCE);
	}
	else if (direction == "est")
	{
		std::cout << "Vous pénétrez dans une chambre...\n";
		changer_salle(BUREAU_BRETT);
	}
	else
	{
		std::cout << "Vous sortez de la pièce...\n";
		changer_salle(COULOIR_ETAGE3);
	}
}

static const Salle salle_de_vie_lieutenants = {
	.decrire = salle_de_vie_lieutenants_decrire,
	.aller = salle_de_vie_lieutenants_aller,
};

// ============================================================
// Étage 3 : le bureau de Detmer (on y trouve l'eau)
// ============================================================

static void bureau_detmer_decrire()
{
	std::cout << "Vous êtes dans le bureau du Lieutenant Brody Detmer.\n";
	std::cout << "Ce n'est pas très bien rangé. Une gamelle et de la nourriture pour chat traînent par terre.\n";
	std::cout << "Il n'y a, à première vue, rien qui ne soit digne d'intérêt dans cette salle.\n";
}

static void bureau_detmer_aller(const std::string& direction)
{
	sortie_unique(direction, "sud", "Vous quittez la pièce...\n", SALLE_DE_VIE_LIEUTENANTS, "Vous ne pouvez pas sortir par là !\n");
}

static void bureau_detmer_prendre()
{
	if (deja_pris("eau")) prendre_default();
	else
	{
		std::cout << "Vous prenez une bouteille d'eau.\n";
		ramasser("eau");
	}
}

static const Salle bureau_detmer = {
	.decrire = bureau_detmer_decrire,
	.aller = bureau_detmer_aller,
	.prendre = bureau_detmer_prendre,
};

// ============================================================
// Étage 3 : le bureau de Lawrence (on y trouve la clé 3)
// ============================================================

static void bureau_lawrence_decrire()
{
	std::cout << "Vous êtes dans le bureau du Lieutenant Edgar Lawrence.\n";
	std::cout << "Ce bureau est un bazar indescriptible...\n";
}

static void bureau_lawrence_aller(const std::string& direction)
{
	sortie_unique(direction, "nord", "Vous quittez la pièce...\n", SALLE_DE_VIE_LIEUTENANTS, "Vous ne pouvez pas sortir par là !\n");
}

static void bureau_lawrence_prendre()
{
	if (deja_pris("clé3")) prendre_default();
	else
	{
		std::cout << "En fouillant dans les affaires désordonnées, vous trouvez une clé magnétique avec un '3' marqué dessus.\n";
		std::cout << "Vous vous demandez ce qu'elle fait ici avant de vous souvenir que l'un de vos officiers, le Lieutenant Wong, a perdu la clé de sa\nchambre juste avant son départ en permission.\n";
		ramasser("clé3");
	}
}

static const Salle bureau_lawrence = {
	.decrire = bureau_lawrence_decrire,
	.aller = bureau_lawrence_aller,
	.prendre = bureau_lawrence_prendre,
};

// ============================================================
// Étage 3 : le bureau de Brett (on y trouve la carte holographique)
// ============================================================

static void bureau_brett_decrire()
{
	std::cout << "Vous êtes dans le bureau du Lieutenant Amelia D. Brett.\n";
	std::cout << "Son bureau est impeccable. Un grand atlas de la Terre est posé sur la table.\n";
	if (!deja_pris("carte")) std::cout << "Une carte holographique de l'espace illumine la pièce.\n";
}

static void bureau_brett_aller(const std::string& direction)
{
	sortie_unique(direction, "ouest", "Vous quittez la pièce...\n", SALLE_DE_VIE_LIEUTENANTS, "Vous ne pouvez pas sortir par là !\n");
}

static void bureau_brett_prendre()
{
	if (deja_pris("carte")) prendre_default();
	else
	{
		std::cout << "Vous débranchez la carte holographique et la prenez avec vous.\n";
		ramasser("carte");
	}
}

static const Salle bureau_brett = {
	.decrire = bureau_brett_decrire,
	.aller = bureau_brett_aller,
	.prendre = bureau_brett_prendre,
};

// ============================================================
// Étage 2 : le couloir des espaces de vie des soldats
// ============================================================

static void couloir_etage2_decrire()
{
	std::cout << "Vous êtes dans le couloir de l'étage 2.\n";
	std::cout << "Une plaque en métal sur le mur au nord indique : 'ESPACES DE VIE DES SOLDATS'.\n";
	std::cout << "Il y a deux portes à l'ouest et à l'est.\n";
}

static void couloir_etage2_aller(const std::string& direction)
{
	if (direction == "nord") std::cout << "Il n'y a pas de porte dans cette direction.\n";
	else if (direction == "sud")
	{
		std::cout << "Vous pénétrez dans l'ascenseur...\n\n";
		changer_salle(ASCENSEUR);
	}
	else if (direction == "ouest")
	{
		std::cout << "Vous prenez la porte ouest...\n";
		changer_salle(DORTOIR_SOLDATS);
	}
	else
	{
		std::cout << "Vous prenez la porte est...\n";
		changer_salle(SALLE_D_EAU);
		salle_d_eau_visitee = true;
	}
}

static const Salle couloir_etage2 = {
	.decrire = couloir_etage2_decrire,
	.aller = couloir_etage2_aller,
};

// ============================================================
// Étage 2 : le dortoir des soldats (on y trouve la serviette)
// ============================================================

static void dortoir_soldats_decrire()
{
	std::cout << "Vous êtes dans le dortoir des Soldats.\n";
	std::cout << "Cette pièce est immense et remplie de lits superposés et de casiers. Vous trouverez peut-être quelque chose d'intéressant...\n";
}

static void dortoir_soldats_aller(const std::string& direction)
{
	sortie_unique(direction, "est", "Vous sortez des dortoirs...\n", COULOIR_ETAGE2, "La sortie n'est pas dans cette direction !\n");
}

static void dortoir_soldats_prendre()
{
	if (deja_pris("serviette")) prendre_default();
	else
	{
		std::cout << "Vous constatez avec désarroi que beaucoup d'effets personnels n'ont pas été rangés dans les casiers avant les départs en permission.\n";
		std::cout << "En fouillant sous les lits superposés, vous trouvez une serviette de bain.\n";
		ramasser("serviette");
	}
}

static void dortoir_soldats_parler()
{
	std::cout << "Cette salle est énorme, mais tristement vide.\n";
}

static const Salle dortoir_soldats = {
	.decrire = dortoir_soldats_decrire,
	.aller = dortoir_soldats_aller,
	.prendre = dortoir_soldats_prendre,
	.parler = dortoir_soldats_parler,
};

// ============================================================
// Étage 2 : la salle d'eau (la clé 4 ouvre celle des femmes, où se trouve la clé 2)
// ============================================================

static void salle_d_eau_decrire()
{
	std::cout << "Vous êtes dans la salle d'eau commune des Soldats.\n";
	if (acces_salle_d_eau_femmes) std::cout << "Les deux salles d'eau sont ouvertes.\n";
	else std::cout << "Celle des hommes est ouverte, mais celle des femmes est verrouillée et c'est Sugar qui a la clé.\n";
}

static void salle_d_eau_aller(const std::string& direction)
{
	sortie_unique(direction, "ouest", "Vous sortez de la salle d'eau...\n", COULOIR_ETAGE2, "La sortie n'est pas dans cette direction !\n");
}

static void salle_d_eau_prendre()
{
	if (acces_salle_d_eau_femmes && !deja_pris("clé2"))
	{
		std::cout << "En inspectant les cabines de douche des femmes, vous trouvez une clé magnétique avec un '2' marqué dessus.\n";
		std::cout << "Mais qu'est-ce que ça fait là ??\n";
		ramasser("clé2");
	}
	else prendre_default();
}

static bool salle_d_eau_utiliser(const std::string& objet)
{
	if (objet != "clé4") return false;
	std::cout << "Vous insérez la clé magnétique dans une fente située près de la porte de la salle d'eau des femmes.\n";
	retirer(objet);
	acces_salle_d_eau_femmes = true;
	return true;
}

static const Salle salle_d_eau_salle = {
	.decrire = salle_d_eau_decrire,
	.aller = salle_d_eau_aller,
	.prendre = salle_d_eau_prendre,
	.utiliser = salle_d_eau_utiliser,
};

// ============================================================
// Étage 1 : le couloir des salles communes
// ============================================================

static void couloir_etage1_decrire()
{
	std::cout << "Vous êtes dans le couloir de l'étage 1.\n";
	std::cout << "Une plaque en métal sur le mur au nord indique : 'SALLES COMMUNES'.\n";
	std::cout << "Il y a deux portes à l'ouest et à l'est.\n";
}

static void couloir_etage1_aller(const std::string& direction)
{
	if (direction == "nord") std::cout << "Il n'y a pas de porte dans cette direction...\n";
	else if (direction == "sud")
	{
		std::cout << "Vous pénétrez dans l'ascenseur...\n\n";
		changer_salle(ASCENSEUR);
	}
	else if (direction == "ouest")
	{
		std::cout << "Vous prenez la porte ouest...\n";
		changer_salle(REFECTOIRE);
	}
	else
	{
		std::cout << "Vous prenez la porte est...\n";
		changer_salle(SALLE_POLYVALENTE);
	}
}

static const Salle couloir_etage1 = {
	.decrire = couloir_etage1_decrire,
	.aller = couloir_etage1_aller,
};

// ============================================================
// Étage 1 : le réfectoire (on y trouve le pain ; la porte des cuisines s'ouvre au pied-de-biche)
// ============================================================

static void refectoire_decrire()
{
	std::cout << "Vous êtes dans le réfectoire.\n";
	std::cout << "La salle est immense avec des murs blancs et du mobilier métallisé. Quelques restes de nourriture trainent... Vous vous dites que vos Soldats sont très mal élevés !\n";
	std::cout << "Une porte en fer à l'ouest mène vers les cuisines.\n";
}

static void refectoire_aller(const std::string& direction)
{
	if (direction == "ouest")
	{
		if (acces_cuisines)
		{
			std::cout << "Vous prenez la porte ouest...\n";
			changer_salle(CUISINES);
		}
		else std::cout << "La porte est bloquée et impossible à ouvrir.\n";
	}
	else if (direction == "est")
	{
		std::cout << "Vous prenez la porte est...\n";
		changer_salle(COULOIR_ETAGE1);
	}
	else std::cout << "Il n'y a pas de porte dans cette direction.\n";
}

static void refectoire_prendre()
{
	if (deja_pris("pain")) std::cout << "La nourriture qui traîne est immangeable.\n";
	else
	{
		std::cout << "Vous trouvez un quignon de pain.\n";
		ramasser("pain");
	}
}

static bool refectoire_utiliser(const std::string& objet)
{
	if (objet != "pied-de-biche") return false;
	if (acces_cuisines) std::cout << "La porte est déjà ouverte !\n";
	else
	{
		std::cout << "Vous forcez l'ouverture de la porte de fer avec le pied-de-biche.\n";
		std::cout << "Les cuisines du Spacerunner sont maintenant accessibles !\n";
		std::cout << "Vous remettez le pied-de-biche dans votre inventaire.\n";
		acces_cuisines = true;
	}
	return true;
}

static const Salle refectoire = {
	.decrire = refectoire_decrire,
	.aller = refectoire_aller,
	.prendre = refectoire_prendre,
	.utiliser = refectoire_utiliser,
};

// ============================================================
// Étage 1 : les cuisines (on y trouve le poulpe)
// ============================================================

static void cuisines_decrire()
{
	std::cout << "Vous êtes dans les cuisines.\n";
	std::cout << "La salle est petite et sombre. Les ustensiles sont propres et rangés à leur place.\n";
	std::cout << "Le réfrigérateur est branché.\n";
	std::cout << "Pour sortir, prenez la porte est.\n";
}

static void cuisines_aller(const std::string& direction)
{
	sortie_unique(direction, "est", "Vous sortez des cuisines...\n", REFECTOIRE, "La sortie n'est pas dans cette direction !\n");
}

static void cuisines_prendre()
{
	if (deja_pris("poulpe")) std::cout << "Vous ouvrez le réfrigérateur, mais vous le refermez aussitôt car vous réalisez que vous avez déjà pris un tentacule de poulpe.\n";
	else
	{
		std::cout << "Vous ouvrez le réfrigérateur. Les seules nourritures qui restent sont des tentacules de poulpe. Vous n'en mangez jamais car vous\ntrouvez ça infect.\n";
		std::cout << "Vous prenez un tentacule et laissez le reste en place.\n";
		ramasser("poulpe");
	}
}

static const Salle cuisines = {
	.decrire = cuisines_decrire,
	.aller = cuisines_aller,
	.prendre = cuisines_prendre,
};

// ============================================================
// Étage 1 : la salle polyvalente (on y prépare la potion au micro-ondes)
// ============================================================

static void salle_polyvalente_decrire()
{
	std::cout << "Vous êtes dans la salle polyvalente, le lieu où vous faites vos discours aux Soldats et préparez toutes vos opérations.\n";
	std::cout << "Dans cette salle se trouvent divers objets et, plus étonnant encore, un four à micro-ondes.\n";
	std::cout << "Pour sortir, prenez la porte ouest.\n";
}

static void salle_polyvalente_aller(const std::string& direction)
{
	sortie_unique(direction, "ouest", "Vous sortez de la salle polyvalente...\n", COULOIR_ETAGE1, "La sortie n'est pas dans cette direction !\n");
}

static void salle_polyvalente_prendre()
{
	std::cout << "Vous trouvez des brouillons de discours, un drapeau de l'OPU, un planisphère et quelques plans de bataille, mais votre intuition vous\ndit que ces objets vous seront inutiles.\n";
}

static void micro_ondes()
{
	std::cout << "Vous fermez le four à micro-ondes et démarrez la cuisson. Dès que vous entendez le 'bip' caractéristique, vous ouvrez le four et récupérez son contenu. C'est de la potion de Mère-Nature !\n";
	std::cout << "Vous prenez le bol de potion et le rangez dans votre inventaire.\n";
}

// Appelé après avoir mis un ingrédient dans le bol : la potion est prête quand les quatre y sont
static void verifier_potion()
{
	if (deja_utilise("poudre") && deja_utilise("feuilles") && deja_utilise("eau") && deja_utilise("poulpe"))
	{
		micro_ondes();
		ramasser("potion");
		if (!deja_pris("pistolet")) arme();
	}
}

static bool salle_polyvalente_utiliser(const std::string& objet)
{
	if (objet == "bol")
	{
		std::cout << "Vous ouvrez le four à micro-ondes et déposez le bol à l'intérieur.\n";
		retirer(objet);
		return true;
	}

	// Les ingrédients ne peuvent être mis qu'une fois le bol dans le four
	if (!deja_utilise("bol")) return false;

	if (objet == "poudre") std::cout << "Vous versez la poudre dans le bol.\n";
	else if (objet == "feuilles") std::cout << "Vous déposez les feuilles dans le bol.\n";
	else if (objet == "eau") std::cout << "Vous versez l'eau dans le bol.\n";
	else if (objet == "poulpe") std::cout << "Vous déposez le poulpe dans le bol.\n";
	else return false;

	retirer(objet);
	verifier_potion();
	return true;
}

static const Salle salle_polyvalente = {
	.decrire = salle_polyvalente_decrire,
	.aller = salle_polyvalente_aller,
	.prendre = salle_polyvalente_prendre,
	.utiliser = salle_polyvalente_utiliser,
};

// ============================================================
// Étage 0 : le couloir de l'infirmerie et de l'armement
// ============================================================

static void couloir_etage0_decrire()
{
	std::cout << "Vous êtes dans le couloir de l'étage 0.\n";
	std::cout << "Une plaque en métal sur le mur au nord indique : 'INFIRMERIE ET ARMEMENT'.\n";
	std::cout << "Il y a deux portes à l'ouest et à l'est.\n";
}

static void couloir_etage0_aller(const std::string& direction)
{
	if (direction == "nord") std::cout << "Ce n'est clairement pas le moment de sortir du Spacerunner ! Vous avez une Princesse à sauver !\n";
	else if (direction == "sud")
	{
		std::cout << "Vous pénétrez dans l'ascenseur...\n\n";
		changer_salle(ASCENSEUR);
	}
	else if (direction == "ouest")
	{
		if (acces_infirmerie)
		{
			std::cout << "Vous prenez la porte ouest...\n";
			changer_salle(INFIRMERIE);
		}
		else std::cout << "La porte est verrouillée.\n";
	}
	else
	{
		std::cout << "Vous prenez la porte est...\n";
		changer_salle(SALLE_DES_ARMES);
	}
}

static bool couloir_etage0_utiliser(const std::string& objet)
{
	if (objet != "clé1") return false;
	std::cout << "Vous insérez la clé magnétique dans une fente située à côté de la porte.\n";
	retirer(objet);
	acces_infirmerie = true;
	return true;
}

static const Salle couloir_etage0 = {
	.decrire = couloir_etage0_decrire,
	.aller = couloir_etage0_aller,
	.utiliser = couloir_etage0_utiliser,
};

// ============================================================
// Étage 0 : l'infirmerie (fermée par la clé 1 ; le coffre-fort contient les dossiers médicaux)
// ============================================================

static void infirmerie_decrire()
{
	std::cout << "Vous êtes dans l'infirmerie du Professeur Corbin Callahan Jr.\n";
	std::cout << "Sur une table se trouvent des soins de première nécessité et un coffre-fort. Pour l'ouvrir, il faut taper un code.\n";
	std::cout << "Au nord se trouvent les dortoirs rattachés à l'infirmerie. À l'est se trouve le couloir.\n";
	if (!coffre_ouvert)
	{
		std::cout << "Le coffre fort affiche le message suivant : 'Veuillez entrer le mot de passe'.\n";
		std::string mdp;
		std::getline(std::cin, mdp);
		if (mdp == "noiamyourfather")
		{
			std::cout << "'Le mot de passe est correct'.\n\n";
			std::cout << "Le coffre-fort du Professeur Callahan est ouvert !\n";
			coffre_ouvert = true;
		}
		else std::cout << "'Le mot de passe est incorrect'.\n";
	}
}

static void infirmerie_aller(const std::string& direction)
{
	if (direction == "nord")
	{
		std::cout << "Vous pénétrez dans les dortoirs...\n";
		changer_salle(DORTOIR_INFIRMERIE);
	}
	else if (direction == "est")
	{
		std::cout << "Vous sortez de l'infirmerie...\n";
		changer_salle(COULOIR_ETAGE0);
	}
	else std::cout << "Il n'y a pas de porte dans cette direction.\n";
}

static void infirmerie_prendre()
{
	if (!coffre_ouvert) std::cout << "Le coffre-fort est fermé.\n";
	else if (possede("dossiers")) std::cout << "Il ne vaut mieux pas trop toucher aux affaires du Professeur. Il risque de s'en apercevoir.\n";
	else
	{
		std::cout << "Dans le coffre-fort se trouvent divers médicaments pouvant provoquer de fortes dépendances, ainsi que les dossiers médicaux de tous les passagers du Spacerunner.\n";
		std::cout << "Vous prenez les dossiers médicaux des officiers et laissez le reste.\n";
		ramasser("dossiers");
	}
}

static const Salle infirmerie = {
	.decrire = infirmerie_decrire,
	.aller = infirmerie_aller,
	.prendre = infirmerie_prendre,
};

// ============================================================
// Étage 0 : le dortoir de l'infirmerie (on y trouve la note 2)
// ============================================================

static void dortoir_infirmerie_decrire()
{
	std::cout << "Vous êtes dans le dortoir de l'infirmerie.\n";
	std::cout << "Des lits sont disposés contre les murs. Ils ont l'air confortables.\n";
	std::cout << "Une lampe à la lumière douce et apaisante éclaire la pièce. Vous vous remémorez les semaines que vous y avez passées alité, victime\ndu syndrome des Sauts Froids, avec le Professeur et Roryn à votre chevet.\n";
}

static void dortoir_infirmerie_aller(const std::string& direction)
{
	sortie_unique(direction, "sud", "Vous retournez dans l'infirmerie...\n", INFIRMERIE, "Il n'y a pas de porte dans cette direction.\n");
}

static void dortoir_infirmerie_prendre()
{
	if (possede("note2")) prendre_default();
	else
	{
		std::cout << "En fouillant dans le dortoir, vous trouvez une feuille de bloc-note.\n";
		ramasser("note2");
	}
}

static const Salle dortoir_infirmerie = {
	.decrire = dortoir_infirmerie_decrire,
	.aller = dortoir_infirmerie_aller,
	.prendre = dortoir_infirmerie_prendre,
};

// ============================================================
// Étage 0 : la salle des armes (on y trouve le pistolet laser)
// ============================================================

static void salle_des_armes_decrire()
{
	std::cout << "Vous êtes dans la salle des armes.\n";
	std::cout << "C'est ici que sont entreposées toutes les armes à feu que les Soldats du Spacerunner utilisent en combat, ainsi que des munitions.\n";
	std::cout << "Il y a des fusils à photons et des pistolets laser.\n";
}

static void salle_des_armes_aller(const std::string& direction)
{
	if (direction == "nord")
	{
		std::cout << "Vous pénétrez dans une pièce annexe...\n";
		changer_salle(SALLE_DES_MISSILES);
	}
	else if (direction == "ouest")
	{
		std::cout << "Vous retournez dans le couloir...\n";
		changer_salle(COULOIR_ETAGE0);
	}
	else std::cout << "Il n'y a pas de porte dans cette direction.\n";
}

static void salle_des_armes_prendre()
{
	if (deja_pris("pistolet")) std::cout << "Vous êtes déjà armé !\n";
	else
	{
		std::cout << "Vous prenez un pistolet laser parce que cette arme est cool.\n";
		std::cout << "(Et aussi parce que vous éprouvez une aversion totale pour les fusils à photons depuis votre entraînement militaire infernal à\nl'Académie des Uniformes Rouges...)\n";
		ramasser("pistolet");
		verifier_decollage();
	}
}

static const Salle salle_des_armes = {
	.decrire = salle_des_armes_decrire,
	.aller = salle_des_armes_aller,
	.prendre = salle_des_armes_prendre,
};

// ============================================================
// Étage 0 : la salle des missiles (Félicie le chat garde le pied-de-biche)
// ============================================================

static void salle_des_missiles_decrire()
{
	std::cout << "Vous êtes dans la salle d'armement des missiles.\n";
	std::cout << "Les missiles atomiques du Spacerunner sont préparés dans cette salle et les obus sont directement expédiés aux canons du vaisseau\ngrâce à des tuyaux sous pression.\n";
	std::cout << "La mise à feu est quant à elle ordonnée par les officiers depuis la passerelle.\n";
	if (!deja_pris("pied-de-biche"))
	{
		std::cout << "Vous entendez un feulement. Vous vous retournez brusquement et découvrez Félicie, le chat du Lieutenant Detmer.\n";
		std::cout << "Vous détestez Félicie. Elle passe ses journées à manger, à se cacher dans des conduits ou à griffer vos Soldats.\n";
		std::cout << "L'animal tient un objet métallique entre ses pattes.\n";
	}
}

static void salle_des_missiles_aller(const std::string& direction)
{
	sortie_unique(direction, "sud", "Vous retournez dans la salle principale...\n", SALLE_DES_ARMES, "Il n'y a pas de porte dans cette direction.\n");
}

static void salle_des_missiles_prendre()
{
	if (deja_pris("pied-de-biche"))
	{
		std::cout << "Félicie s'est faufilée dans un conduit trop étroit pour que vous puissiez passer.\n";
		std::cout << "Vous pouvez dire adieu à votre morceau de pain...\n";
	}
	else if (chat_parti)
	{
		std::cout << "Vous prenez un pied-de-biche.\n";
		ramasser("pied-de-biche");
	}
	else
	{
		std::cout << "Vous essayez de prendre l'objet que garde jalousement Félicie, mais elle fait le gros dos et se montre menaçante.\n";
		std::cout << "Vous n'insistez pas.\n";
	}
}

static bool salle_des_missiles_utiliser(const std::string& objet)
{
	if (objet != "pain") return false;
	std::cout << "Vous saisissez votre morceau de pain et le lancez à l'autre bout de la pièce.\n";
	std::cout << "- Hé, Félicie ! Attrape !\n";
	std::cout << "Le chat bondit en miaulant, attrape le quignon et se sauve.\n";
	retirer(objet);
	chat_parti = true;
	return true;
}

static const Salle salle_des_missiles = {
	.decrire = salle_des_missiles_decrire,
	.aller = salle_des_missiles_aller,
	.prendre = salle_des_missiles_prendre,
	.utiliser = salle_des_missiles_utiliser,
};

// ============================================================
// Étage -1 : la salle des machines (fermée par mot de passe ; réparation du moteur)
// ============================================================

static void salle_des_machines_decrire()
{
	std::cout << "Vous êtes dans la salle des machines.\n";
	std::cout << "L'accès est réservé au personnel autorisé.\n";
	std::cout << "C'est ici que le Lieutenant Wong travaille.\n";
	std::cout << "C'est dans cette gigantesque salle que se trouvent le moteur dit 'classique' et le moteur supralumique.\n";
	std::cout << "Le moteur classique carbure au kérosène de synthèse très concentré.\n";
	std::cout << "Il est utilisé pour les déplacements d'une planète à une autre située dans un même système stellaire.\n";
	std::cout << "Le moteur supralumique fonctionne grâce à de l'antimatière.\n";
	std::cout << "Il sert à voyager entre deux distances très éloignées.\n";
	std::cout << "Le Lieutenant Wong vous a déjà montré au cours d'une inspection mensuelle les emplacements de ces deux moteurs.\n";
	std::cout << "Vous vous dirigez vers le moteur supralumique. Il est tout noir et très imposant. Des cuves de refroidissement se trouvent à côté du moteur pour éviter toute surchauffe.\n";
	if (!deja_pris("couvercle")) std::cout << "La première étape consiste à enlever le couvercle du compartiment où est stockée l'antimatière.\n";
}

static void salle_des_machines_aller(const std::string& direction)
{
	sortie_unique(direction, "sud", "Vous pénétrez dans l'ascenseur...\n\n", ASCENSEUR, "Il n'y a pas de porte dans cette direction. Pour sortir, prenez l'ascenseur au sud.\n");
}

static void salle_des_machines_prendre()
{
	if (!couvercle_debloque)
	{
		std::cout << "Vous essayez de retirer le couvercle du compartiment en utilisant la technique que le Lieutenant Wong vous a montrée.\n";
		std::cout << "Malgré vos efforts, le couvercle ne bouge pas d'un pouce.\n";
		std::cout << "Il semble être coincé.\n";
	}
	else if (deja_pris("couvercle")) prendre_default();
	else
	{
		std::cout << "Vous retirez le couvercle sans effort.\n";
		std::cout << "Vous constatez qu'un des dix tubes d'antimatière dans le compartiment est endommagé.\n";
		std::cout << "Heureusement, les dégâts ne sont pas importants et il n'y a donc pas de danger, mais le moteur supralumique ne fonctionnera pas tant\nque le tube ne sera pas remplacé.\n";
		std::cout << "Les dégâts ne sont pas dus à l'usure et vous privilégiez la piste du sabotage.\n";
		ramasser("couvercle");
	}
}

// La réparation se fait dans l'ordre : pied-de-biche, prendre le couvercle, tube, serviette, couvercle
static bool salle_des_machines_utiliser(const std::string& objet)
{
	if (objet == "pied-de-biche")
	{
		if (acces_cuisines)
		{
			std::cout << "Vous utilisez le pied-de-biche sur le couvercle.\n";
			std::cout << "Vous réussissez à débloquer le couvercle, mais le pied-de-biche se casse et est désormais inutilisable.\n";
			retirer(objet);
			couvercle_debloque = true;
		}
		else std::cout << "Vous avez l'intuition qu'il faut utiliser cet objet autre part avant de réparer le moteur...\n";
	}
	else if (objet == "tube")
	{
		if (deja_pris("couvercle"))
		{
			std::cout << "Vous retirez délicatement le tube abîmé du compartiment et insérez le tube neuf jusqu'à ce que vous entendiez un 'clic'.\n";
			std::cout << "Vous jetez le tube abîmé dans une caisse prévue à cet effet.\n";
			std::cout << "Il faut maintenant nettoyer le compartiment pour enlever toutes les poussières susceptibles d'endommager les autres tubes.\n";
			retirer(objet);
			tube_change = true;
		}
		else std::cout << "Le compartiment est fermé !\n";
	}
	else if (objet == "serviette" && tube_change)
	{
		std::cout << "Vous nettoyez le compartiment avec la serviette. Une fois que vous avez terminé, vous jetez la serviette dans une poubelle.\n";
		std::cout << "Tout est propre ! Il ne vous reste plus qu'à fermer le compartiment.\n";
		retirer(objet);
		compartiment_nettoye = true;
	}
	else if (objet == "couvercle")
	{
		if (compartiment_nettoye)
		{
			std::cout << "Vous remettez le couvercle en place.\n";
			std::cout << "Au bout de quelques minutes, vous entendez un vrombissement provenant du moteur.\n";
			std::cout << "Vous entendez la voix de Sugar van Houten à travers votre communicateur.\n";
			std::cout << "- Commandant, mon tableau de bord indique que le moteur supralumique fonctionne. Vous confirmez ?\n";
			std::cout << "- Oui, je vais annoncer la bonne nouvelle à tout le monde sur la passerelle.\n";
			std::cout << "- Très bien, Commandant. On vous attend.\n";
			retirer(objet);
			moteur_repare = true;
		}
		else std::cout << "Ne brûlez pas les étapes !\n";
	}
	else return false;
	return true;
}

static const Salle salle_des_machines = {
	.decrire = salle_des_machines_decrire,
	.aller = salle_des_machines_aller,
	.prendre = salle_des_machines_prendre,
	.utiliser = salle_des_machines_utiliser,
};

// ============================================================

// Dans le même ordre que l'enum NumSalle de niveau2.h
static const Salle* const salles[NOMBRE_DE_SALLES] = {
	&passerelle,
	&ascenseur_salle,
	&couloir_etage3,
	&salle_de_vie_officiers,
	&chambre_wong,
	&chambre_van_houten,
	&chambre_meredith,
	&salle_de_vie_lieutenants,
	&bureau_detmer,
	&bureau_lawrence,
	&bureau_brett,
	&couloir_etage2,
	&dortoir_soldats,
	&salle_d_eau_salle,
	&couloir_etage1,
	&refectoire,
	&cuisines,
	&salle_polyvalente,
	&couloir_etage0,
	&infirmerie,
	&dortoir_infirmerie,
	&salle_des_armes,
	&salle_des_missiles,
	&salle_des_machines,
};

const Salle& salle(int num)
{
	return *salles[num];
}

}
