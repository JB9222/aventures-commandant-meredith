#include "affichage.h"
#include "global.h"
#include <map>

// Les textes qui ne dépendent pas de la salle : aide, introductions, inventaire, objets, dossiers médicaux

void afficher_aide()
{
	// Texte qui s'affiche quand on utilise la commande 'aide'
	std::cout << "Liste des commandes :\n";
	std::cout << "- Pour se déplacer, utiliser les commandes 'nord', 'sud', 'est', 'ouest'\n";
	std::cout << "- 'aide' : affiche la liste des commandes possibles\n";
	std::cout << "- 'examiner' (suivi du nom de l'objet) : affiche la description d'un objet de l'inventaire\n";
	std::cout << "- 'inventaire' : affiche le contenu de l'inventaire\n";
	std::cout << "- 'parler' : parler à une personne présente dans la salle\n";
	std::cout << "- 'prendre' : ajouter à l'inventaire un objet présent dans la salle\n";
	std::cout << "- 'quitter' : quitter le jeu (attention, il n'y a pas de sauvegarde !)\n";
	std::cout << "- 'regarder' : affiche une description de la pièce\n";
	std::cout << "- 'utiliser' (suivi du nom de l'objet) : utiliser un objet de l'inventaire. L'objet disparaît ensuite de l'inventaire\n";
}

// La description de chaque objet, pour la commande 'examiner'
static const std::map<std::string, std::string> descriptions = {
	{ "chocolat",       "C'est un chocolat de la marque 'Cocoa Delight' emballé dans du papier doré.\n" },
	{ "clé",            "C'est une petite clé en bronze oxydée.\n" },
	{ "journal",        "C'est un exemplaire du journal quotidien d'Iota Mira datant du mois dernier. La Une est : 'La Princesse héritière Roryn et le\nCommandant Lance Meredith des Uniformes rouges se sont fiancés !'\n" },
	{ "gant",           "C'est un gant de bal en velours bleu nuit assorti à la robe que porte Roryn.\n" },
	{ "clé1",           "C'est une clé magnétique, avec un '1' inscrit dessus, mais vous ne vous souvenez plus quelle porte elle est censée ouvrir.\n" },
	{ "clé2",           "C'est une clé magnétique, avec un '2' inscrit dessus. C'est celle d'une salle de vie du quartier des officiers.\n" },
	{ "clé3",           "C'est une clé magnétique, avec un '3' inscrit dessus. C'est celle du bureau de l'Ingénieur Benjamin Wong.\n" },
	{ "clé4",           "C'est une clé magnétique, avec un '4' inscrit dessus. C'est celle de la salle d'eau des femmes.\n" },
	{ "tube",           "C'est un tube d'antimatière.\n" },
	{ "bol",            "C'est un bol en céramique blanc.\n" },
	{ "poudre",         "C'est une poudre blanche un peu suspecte. Un ingrédient de la potion de Mère-Nature.\n" },
	{ "feuilles",       "Ce sont des feuilles noires séchées. Un ingrédient de la potion de Mère-Nature.\n" },
	{ "eau",            "C'est une bouteille d'eau.\n" },
	{ "note1",          "C'est une note manuscrite. Vous reconnaissez votre écriture, mais vous ne vous souvenez pas quand vous l'avez rédigée. (Taper la commande 'utiliser' pour lire)\n" },
	{ "note2",          "C'est une note manuscrite. Vous reconnaissez l'écriture du Professeur Callahan. (Taper la commande 'utiliser' pour lire)\n" },
	{ "carte",          "C'est une carte holographique en temps réel de la galaxie. Indispensable si l'on voyage en vitesse supralumique.\n" },
	{ "serviette",      "C'est une serviette de bain.\n" },
	{ "liste",          "C'est une liste d'ingrédients. (Taper la commande 'utiliser' pour lire)\n" },
	{ "pied-de-biche",  "C'est un pied-de-biche.\n" },
	{ "pain",           "C'est du pain un peu rassis.\n" },
	{ "poulpe",         "C'est un tentacule de poulpe.\n" },
	{ "dossiers",       "Ce sont les dossiers médicaux des six officiers du Spacerunner, rédigés par Corbin Callahan Jr. (Taper la commande 'utiliser' pour lire)\n" },
	{ "potion",         "C'est de la potion de Mère-Nature contenue dans un bol.\n" },
	{ "pistolet",       "C'est un pistolet laser. Très léger et très pratique.\n" },
	{ "couvercle",      "C'est le couvercle du compartiment des tubes d'antimatière du moteur supralumique.\n" },
};

void afficher_examiner(const std::string& nom)
{
	if (nom.empty()) std::cout << "Je ne sais pas quel objet je dois examiner...\n";
	else if (!possede(nom)) std::cout << "Il n'y a pas de '" << nom << "' dans l'inventaire.\n";
	else
	{
		auto description = descriptions.find(nom);
		if (description != descriptions.end()) std::cout << description->second;
	}
}

void afficher_intro()
{
	// Texte qui s'affiche si on demande à lire l'introduction
	std::cout << "L'action se passe dans le futur, en l'an 100 000 apr. J.-C.\n\n";
	std::cout << "Les hommes ont conquis la Voie Lactée grâce à l'invention du moteur à vitesse supralumique.\n";
	std::cout << "Ils ne trouvèrent pas de civilisations extraterrestres, mais ils fondèrent des colonies sur des exoplanètes terraformées\npartout dans la galaxie.\n";
	std::cout << "La majorité des planètes habitées, dont la Terre, sont membres de l'Organisation des Planètes Unies (OPU), qui est chargée de\nmaintenir la paix dans la Voie Lactée.\n";
	std::cout << "Les soldats de sa branche armée s'appellent les 'Uniformes rouges' et ils sont entièrement dévoués à sa cause.\n";
	std::cout << "Vous incarnez Lance Meredith, un commandant Uniforme rouge à la tête de son propre vaisseau spatial, le 'Spacerunner'.\n";
	std::cout << "Vous et vos amis (les deux officiers Sugar van Houten et Brody Detmer, ainsi que le professeur Corbin Callahan Jr.), membres de\nvotre équipage, profitez d'une permission pour fêter le Nouvel An dans le système stellaire\nIota Mira.\n";
	std::cout << "Votre voyage interstellaire s'est déroulé sans encombre. Le Spacerunner est à présent amarré au spatioport de la planète-capitale,\nIota Mira I.\n";
	std::cout << "Il est 22h00 (heure locale) quand un serviteur du palais royal annonce votre venue. Dans les jardins, la fête a déjà commencé et tous\nles nobles d'Iota Mira sont présents.\n";
	std::cout << "Vos amis se précipitent vers le buffet, mais vous décidez de ne pas les suivre.\n";
	std::cout << "Vous êtes impatient de retrouver le Roi Tresin, mais surtout sa fille, la belle Princesse Roryn, votre bien-aimée.\n";
	std::cout << "Vous vous êtes fiancés il y a peu, avec la bénédiction de son père.\n";
	std::cout << "Vous vous faites du souci pour elle.\n";
	std::cout << "En effet, au cours des deux derniers mois, douze princesses ont disparu aux quatre coins de la Voie Lactée et vous ne participerez\npas aux festivités sans être assuré de sa sécurité.\n";
	std::cout << "Vous décidez de partir à sa recherche.\n\n";
}

void afficher_intro_niveau2()
{
	// Texte qui s'affiche au commencement du niveau 2.
	std::cout << "\nFélicitations ! Vous venez de terminer le niveau 1 !\n";
	std::cout << "Vous commencez maintenant le niveau 2.\n\n";
	std::cout << "Vous montez à bord du Spacerunner, un immense vaisseau spatial terrien de six étages.\n";
	std::cout << "En tant que Commandant du Spacerunner, vous dirigez en temps normal une armée entière d'Uniformes rouges, dont les grades vont du\nsimple Soldat au Lieutenant Commandeur.\n";
	std::cout << "En cette période de permission, seules quatre personnes sont restées à bord : vous, votre Numéro Deux (le Lieutenant Commandeur\nvan Houten), le pilote (le Lieutenant Detmer) ";
	std::cout << "et un civil, le Professeur Callahan, qui est le médecin de l'équipage.\n";
	std::cout << "Vous prenez l'ascenseur et vous vous rendez tous ensemble au dernier étage : la passerelle.\n";
	std::cout << "Callahan s'assoit sur un siège passager, tandis que Detmer s'installe au poste de pilotage.\n";
	std::cout << "D'ordinaire, Van Houten est chargée d'ordonner la mise à feu des missiles à protons, de transmettre vos ordres aux Uniformes rouges\nqui ne sont pas sur la passerelle ";
	std::cout << "et de vous renseigner sur l'environnement spatial.\n";
	std::cout << "Exceptionnellement, elle s'occupe également des machines du vaisseau.\n";
	std::cout << "- Van Houten, lancez une analyse moléculaire de l'espace environnant.\n";
	std::cout << "- Commandant, il y a des résidus d'antimatière consécutifs à un voyage supralumique aux coordonnées suivantes.\n";
	std::cout << "Elle vous montre une zone du ciel sur une interface numérique.\n";
	std::cout << "- Ces résidus sont là depuis une vingtaine de minutes, Commandant.\n";
	std::cout << "- Ce sont eux ! Ah, le monstre ! Il va me le payer !\n";
	std::cout << "- Le mouvement des particules montre que le vaisseau s'est dirigé vers le système stellaire Scaroid.\n";
	std::cout << "- Très bien, Lieutenant. Verrouillez la porte d'accès. Tout le monde, attachez vos ceintures. Lieutenant Detmer, enclenchez la phase de décollage.\n";
	std::cout << "Mais votre Lieutenant Commandeur s'écrie :\n";
	std::cout << "- Attendez, Commandant ! Il y a un problème !\n\n";
	std::cout << "Que se passe-t-il ?\n\n";
}

void afficher_intro_niveau3()
{
	std::cout << "Pour que les vingt minutes de trajet passent plus vite, Detmer a mis un disque d'un groupe de rock archaïque : les Beatles. Vous écoutez la chanson 'All You Need is Love' mais elle ne parvient pas à vous remonter le moral...\n";
	std::cout << "Sur votre tableau de bord, vous visualisez le temps de trajet restant avant votre arrivée dans le système de Scaroid.\n";
	std::cout << "Vous vous sentez de plus en plus nerveux. Vous serrez entre vos doigts votre pistolet laser.\n";
	std::cout << "- Voulez-vous un sédatif, Commandant ? demande Callahan\n";
	std::cout << "- Non merci Professeur, vous répondez. Je dois rester alerte.\n";
	std::cout << "- Je comprends.\n";
	std::cout << "Bien que le trajet soit court, il semble, dans votre angoisse, durer une éternité.\n";
	// todo
}

void afficher_inventaire()
{
	if (inventaire.empty())
	{
		std::cout << "L'inventaire est vide.\n";
		return;
	}
	std::cout << "Inventaire :\n";
	for (const std::string& objet : inventaire) std::cout << "- " << objet << "\n";
}

// Les dossiers médicaux des officiers, dans l'ordre du menu de l'objet 'dossiers'
struct Dossier
{
	const char* nom;
	const char* prenoms;
	const char* sexe;
	const char* origines;
	const char* nationalites;
	const char* rang;
	const char* profession;
	const char* visite_medicale;
};

static const Dossier dossiers[] = {
	{
		"Meredith", "Lance Quincy", "M",
		"Douvres, Royaume-Uni, TERRE, SYSTÈME SOLAIRE",
		"Terrienne (Britannique)",
		"Commandant",
		"Premier officier et chef de toutes les unités et opérations",
		"Apte au combat. Devrait consommer plus de compléments alimentaires pour compenser son\nmanque de vitamine D.",
	},
	{
		"van Houten", "Sugar", "F",
		"Ex-colonie terrienne BÉTELGEUSE-1, SYSTÈME BÉTELGEUSIEN",
		"Bételgeusienne",
		"Lieutenant Commandeur",
		"Officier en second",
		"Apte au combat. Mais elle commence à consommer de la potion de Mère-Nature à des doses qui risquent d'être dangereuses y compris pour un Bételgeusien en parfaite santé.",
	},
	{
		"Wong", "Benjamin", "M",
		"Vénusia, VÉNUS, SYSTÈME SOLAIRE",
		"Terrienne (Chinoise), Vénusienne",
		"Lieutenant",
		"Ingénieur",
		"Apte au combat. RAS.",
	},
	{
		"Detmer", "Brody Maurice", "M",
		"Seattle, Etats-Unis, TERRE, SYSTÈME SOLAIRE",
		"Terrienne (Américaine)",
		"Lieutenant",
		"Pilote",
		"Apte au combat. Lui ai prescrit un anti-histaminique.",
	},
	{
		"Brett", "Amelia Deneb", "F",
		"Milan, Italie, TERRE, SYSTÈME SOLAIRE",
		"Terrienne (Italo-américaine)",
		"Lieutenant",
		"Copilote",
		"Apte au combat. Lui ai soigné une légère griffure provoquée par Félicie.",
	},
	{
		"Lawrence", "Edgar", "M",
		"Chirontown, Alpha Centauri Bb, SYSTÈME ALPHA-CENTAURIEN B",
		"Alpha-Centaurienne",
		"Lieutenant",
		"Timonier",
		"Apte au combat. RAS.",
	},
};

// "PRÉNOM" ou "PRÉNOMS" selon qu'il y en a un ou plusieurs (séparés par 'separateur')
static std::string etiquette(const std::string& singulier, const std::string& valeur, char separateur)
{
	return valeur.find(separateur) == std::string::npos ? singulier : singulier + "S";
}

void afficher_dossier(const std::string& choix)
{
	// Le joueur tape le numéro du dossier, de 1 à 6
	if (choix.size() != 1 || choix[0] < '1' || choix[0] > '6')
	{
		std::cout << "Ce dossier n'existe pas !\n";
		return;
	}
	const Dossier& d = dossiers[choix[0] - '1'];
	std::cout << "NOM : " << d.nom << "\n";
	std::cout << etiquette("PRÉNOM", d.prenoms, ' ') << " : " << d.prenoms << "\n";
	std::cout << "SEXE : " << d.sexe << "\n";
	std::cout << "ORIGINES : " << d.origines << "\n";
	std::cout << etiquette("NATIONALITÉ", d.nationalites, ',') << " : " << d.nationalites << "\n";
	std::cout << "RANG : " << d.rang << "\n";
	std::cout << "PROFESSION À BORD DU SPACERUNNER : " << d.profession << "\n";
	std::cout << "COMPTE-RENDU DE LA DERNIÈRE VISITE MÉDICALE : " << d.visite_medicale << "\n";
}
