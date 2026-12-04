#include "affichage.h"
#include "global.h"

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

void afficher_examiner(const std::string& nom)
{
	if (nom.empty()) { std::cout << "Je ne sais pas quel objet je dois examiner...\n"; }
	else
	{
		if (possede(nom))
		{
			if (nom == "chocolat") { std::cout << "C'est un chocolat de la marque 'Cocoa Delight' emballé dans du papier doré.\n"; }
			else if (nom == "clé") { std::cout << "C'est une petite clé en bronze oxydée.\n"; }
			else if (nom == "journal") { std::cout << "C'est un exemplaire du journal quotidien d'Iota Mira datant du mois dernier. La Une est : 'La Princesse héritière Roryn et le\nCommandant Lance Meredith des Uniformes rouges se sont fiancés !'\n"; }
			else if (nom == "gant") { std::cout << "C'est un gant de bal en velours bleu nuit assorti à la robe que porte Roryn.\n"; }
			else if (nom == "clé1") { std::cout << "C'est une clé magnétique, avec un '1' inscrit dessus, mais vous ne vous souvenez plus quelle porte elle est censée ouvrir.\n"; }
			else if (nom == "clé2") { std::cout << "C'est une clé magnétique, avec un '2' inscrit dessus. C'est celle d'une salle de vie du quartier des officiers.\n"; }
			else if (nom == "clé3") { std::cout << "C'est une clé magnétique, avec un '3' inscrit dessus. C'est celle du bureau de l'Ingénieur Benjamin Wong.\n"; }
			else if (nom == "clé4") { std::cout << "C'est une clé magnétique, avec un '4' inscrit dessus. C'est celle de la salle d'eau des femmes.\n"; }
			else if (nom == "tube") { std::cout << "C'est un tube d'antimatière.\n"; }
			else if (nom == "bol") { std::cout << "C'est un bol en céramique blanc.\n"; }
			else if (nom == "poudre") { std::cout << "C'est une poudre blanche un peu suspecte. Un ingrédient de la potion de Mère-Nature.\n"; }
			else if (nom == "feuilles") { std::cout << "Ce sont des feuilles noires séchées. Un ingrédient de la potion de Mère-Nature.\n"; }
			else if (nom == "eau") { std::cout << "C'est une bouteille d'eau.\n"; }
			else if (nom == "note1") { std::cout << "C'est une note manuscrite. Vous reconnaissez votre écriture, mais vous ne vous souvenez pas quand vous l'avez rédigée. (Taper la commande 'utiliser' pour lire)\n"; }
			else if (nom == "note2") { std::cout << "C'est une note manuscrite. Vous reconnaissez l'écriture du Professeur Callahan. (Taper la commande 'utiliser' pour lire)\n"; }
			else if (nom == "carte") { std::cout << "C'est une carte holographique en temps réel de la galaxie. Indispensable si l'on voyage en vitesse supralumique.\n"; }
			else if (nom == "serviette") { std::cout << "C'est une serviette de bain.\n"; }
			else if (nom == "liste") { std::cout << "C'est une liste d'ingrédients. (Taper la commande 'utiliser' pour lire)\n"; }
			else if (nom == "pied-de-biche") { std::cout << "C'est un pied-de-biche.\n"; }
			else if (nom == "pain") { std::cout << "C'est du pain un peu rassis.\n"; }
			else if (nom == "poulpe") { std::cout << "C'est un tentacule de poulpe.\n"; }
			else if (nom == "dossiers") { std::cout << "Ce sont les dossiers médicaux des six officiers du Spacerunner, rédigés par Corbin Callahan Jr. (Taper la commande 'utiliser' pour lire)\n"; }
			else if (nom == "potion") { std::cout << "C'est de la potion de Mère-Nature contenue dans un bol.\n"; }
			else if (nom == "pistolet") { std::cout << "C'est un pistolet laser. Très léger et très pratique.\n"; }
			else if (nom == "couvercle") { std::cout << "C'est le couvercle du compartiment des tubes d'antimatière du moteur supralumique.\n"; }
		}
		else
		{
			std::cout << "Il n'y a pas de '" << nom << "' dans l'inventaire.\n";
		}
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
	//Texte qui s'affiche au commencement du niveau 2.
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
	}
	else
	{
		std::cout << "Inventaire :\n";
		for (const std::string& objet : inventaire)
		{
			std::cout << "- " << objet << "\n";
		}
	}
}

void afficher_dossier(const std::string& dossier)
{
	// Les options possibles quand le joueur utilise l'objet 'dossiers'
	if (dossier == "1")
	{
		std::cout << "NOM : Meredith\n";
		std::cout << "PRÉNOMS : Lance Quincy\n";
		std::cout << "SEXE : M\n";
		std::cout << "ORIGINES : Douvres, Royaume-Uni, TERRE, SYSTÈME SOLAIRE\n";
		std::cout << "NATIONALITÉ : Terrienne (Britannique)\n";
		std::cout << "RANG : Commandant\n";
		std::cout << "PROFESSION À BORD DU SPACERUNNER : Premier officier et chef de toutes les unités et opérations\n";
		std::cout << "COMPTE-RENDU DE LA DERNIÈRE VISITE MÉDICALE : Apte au combat. Devrait consommer plus de compléments alimentaires pour compenser son\nmanque de vitamine D.\n";
	}
	else if (dossier == "2")
	{
		std::cout << "NOM : van Houten\n";
		std::cout << "PRÉNOM : Sugar\n";
		std::cout << "SEXE : F\n";
		std::cout << "ORIGINES : Ex-colonie terrienne BÉTELGEUSE-1, SYSTÈME BÉTELGEUSIEN\n";
		std::cout << "NATIONALITÉ : Bételgeusienne\n";
		std::cout << "RANG : Lieutenant Commandeur\n";
		std::cout << "PROFESSION À BORD DU SPACERUNNER : Officier en second\n";
		std::cout << "COMPTE-RENDU DE LA DERNIÈRE VISITE MÉDICALE : Apte au combat. Mais elle commence à consommer de la potion de Mère-Nature à des doses qui risquent d'être dangereuses y compris pour un Bételgeusien en parfaite santé.\n";
	}
	else if (dossier == "3")
	{
		std::cout << "NOM : Wong\n";
		std::cout << "PRÉNOM : Benjamin\n";
		std::cout << "SEXE : M\n";
		std::cout << "ORIGINES : Vénusia, VÉNUS, SYSTÈME SOLAIRE\n";
		std::cout << "NATIONALITÉS : Terrienne (Chinoise), Vénusienne\n";
		std::cout << "RANG : Lieutenant\n";
		std::cout << "PROFESSION À BORD DU SPACERUNNER : Ingénieur\n";
		std::cout << "COMPTE-RENDU DE LA DERNIÈRE VISITE MÉDICALE : Apte au combat. RAS.\n";
	}
	else if (dossier == "4")
	{
		std::cout << "NOM : Detmer\n";
		std::cout << "PRÉNOMS : Brody Maurice\n";
		std::cout << "SEXE : M\n";
		std::cout << "ORIGINES : Seattle, Etats-Unis, TERRE, SYSTÈME SOLAIRE\n";
		std::cout << "NATIONALITÉ : Terrienne (Américaine)\n";
		std::cout << "RANG : Lieutenant\n";
		std::cout << "PROFESSION À BORD DU SPACERUNNER : Pilote\n";
		std::cout << "COMPTE-RENDU DE LA DERNIÈRE VISITE MÉDICALE : Apte au combat. Lui ai prescrit un anti-histaminique.\n";
	}
	else if (dossier == "5")
	{
		std::cout << "NOM : Brett\n";
		std::cout << "PRÉNOMS : Amelia Deneb\n";
		std::cout << "SEXE : F\n";
		std::cout << "ORIGINES : Milan, Italie, TERRE, SYSTÈME SOLAIRE\n";
		std::cout << "NATIONALITÉ : Terrienne (Italo-américaine)\n";
		std::cout << "RANG : Lieutenant\n";
		std::cout << "PROFESSION À BORD DU SPACERUNNER : Copilote\n";
		std::cout << "COMPTE-RENDU DE LA DERNIÈRE VISITE MÉDICALE : Apte au combat. Lui ai soigné une légère griffure provoquée par Félicie.\n";
	}
	else if (dossier == "6")
	{
		std::cout << "NOM : Lawrence\n";
		std::cout << "PRÉNOM : Edgar\n";
		std::cout << "SEXE : M\n";
		std::cout << "ORIGINES : Chirontown, Alpha Centauri Bb, SYSTÈME ALPHA-CENTAURIEN B\n";
		std::cout << "NATIONALITÉ : Alpha-Centaurienne\n";
		std::cout << "RANG : Lieutenant\n";
		std::cout << "PROFESSION À BORD DU SPACERUNNER : Timonier\n";
		std::cout << "COMPTE-RENDU DE LA DERNIÈRE VISITE MÉDICALE : Apte au combat. RAS.\n";
	}
	else { std::cout << "Ce dossier n'existe pas !\n"; }
}