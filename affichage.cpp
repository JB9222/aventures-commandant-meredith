#include "affichage.h"
#include "global.h"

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

//Afficher la description des salles
void afficher_description_salle()
{
	if (niveau == 1)
	{
		switch (num_salle)
		{
			case 0:
				std::cout << "Vous êtes dans les jardins du palais.\n";
				std::cout << "Le brouhaha des convives se mêle aux airs de valses joués par un orchestre symphonique.\n";
				std::cout << "À l'ouest se trouve un accès qui mène vers la salle de bal.\n";
				std::cout << "Un homme vous fait signe.\n";
				break;

			case 1:
				std::cout << "Vous êtes dans la salle de bal.\n";
				std::cout << "Les convives épuisés par le bruit dans les jardins se sont refugiés dans cette pièce pour danser tranquillement.\n";
				std::cout << "Des portes se trouvent dans toutes les directions et communiquent avec le reste du palais.\n";
				if (acces_trone) std::cout << "Le garde s'est écarté de la porte ouest pour vous laisser passer.\n";
				else std::cout << "Un soldat garde stoiquement la porte ouest.\n";
				break;

			case 2:
				std::cout << "Vous êtes dans la galerie des irisations, inondée par la clarté lunaire et les lampes extérieures.\n";
				std::cout << "La longue baie vitrée multicolore à l'est donne une vue splendide sur les jardins. Vous vous remémorez les longues balades au\nclair des lunes que vous avez faites en compagnie de Roryn.\n";
				std::cout << "À l'ouest se trouve une porte et un escalier menant aux étages supérieurs.\n";
				std::cout << "Vous savez qu'il est inutile d'emprunter les escaliers car les appartements de votre fiancée se trouvent au rez-de-chaussée.\n";
				std::cout << "Au nord se trouve une grande porte richement décorée, ";
				if (std::find(inventaire.begin(), inventaire.end(), "gant") == inventaire.end()) std::cout << "devant laquelle se tient un garde physiquement semblable à celui qui se trouve dans la salle de bal.\n";
				else std::cout << "mais le garde du corps de Roryn est absent.\n";
				break;

			case 3:
				std::cout << "Vous êtes dans un salon.\n";
				std::cout << "La pièce est petite et sans fenêtres, mais très confortable. Elle est éclairée par une jolie lampe suspendue.\n";
				std::cout << "Des canapés moelleux sont disposés autour d'un téléviseur qui diffuse en continu les actualités de la Voie Lactée.\n";
				std::cout << "Un homme est endormi sur un des canapés. En regardant ses vêtements, vous déterminez qu'il s'agit d'un jeune commis de cuisine.\n";
				if (std::find(objets_pris.begin(), objets_pris.end(), "clé") == objets_pris.end()) std::cout << "Vous croyez voir une étrange lueur sous le canapé où dors le commis...\n";
				std::cout << "La seule sortie est une porte à l'est qui mène vers la galerie des irisations.\n";
				break;

			case 4:
				std::cout << "Vous êtes dans les cuisines.\n";
				std::cout << "Il semblerait que vous soyez entré dans les cuisines via une porte dérobée.\n";
				std::cout << "Vous n'avez rien à faire là, alors vous essayez de rester discret.\n";
				std::cout << "Il y a deux portes. La porte principale mène vers la salle du trône, mais vous vous ferez repérer si vous passez par là.\n";
				std::cout << "En effet, vous voyez au loin beaucoup de cuisiniers et de serviteurs chargés de victuailles et de vaisselle d'argent emprunter cette porte.\n";
				std::cout << "Pour quitter cette pièce, vous n'aurez pas d'autre choix que de sortir par la porte d'où vous êtes venu.\n";
				std::cout << "À l'ouest se trouvent des caisses pleines de provisions, mais vous n'avez pas faim. À l'est se trouve une pile de journaux.\n";
				break;

			case 5:
				std::cout << "Vous êtes dans les appartements de la Princesse Roryn d'Iota Mira, héritière de la Couronne.\n";
				std::cout << "Vous reconnaissez immédiatement son petit salon personnel où elle accueille ses proches et ses invités.\n";
				std::cout << "Une table basse ronde est entourée de sièges à accoudoirs très confortables. Il y a également un placard où elle range son service à thé.\n";
				std::cout << "À l'ouest se trouve la porte de sa salle de bain. À l'est se trouve la porte de sa chambre.\n";
				if (std::find(inventaire.begin(), inventaire.end(), "gant") == inventaire.end())
				{
					std::cout << "Roryn est assise à côté de sa table basse. Elle est vêtue d'une robe de bal bouffante bleue nuit certie de lapis-lazulis,\nd'aigue-marines et améthyses et porte un collier ras-du-cou de diamants blancs.\nUn long gant de la même couleur que la robe recouvre son avant-bras gauche.\n";
					std::cout << "Elle sourit en vous voyant.\n";
				}
				else
				{
					std::cout << "Roryn et son garde du corps ne sont pas là. Vous vous dites qu'ils ne doivent pas être loins.\n";
					if (porte1_ouverte && porte2_ouverte) std::cout << "Ils sont peut-être sortis prendre l'air.\n";
					else
					{
						if (porte1_ouverte) std::cout << "Ils sont peut-être dans la chambre à coucher.\n";
						else if (porte2_ouverte) std::cout << "Ils sont peut-être dans la salle de bains.\n";
					}
				}
				break;

			case 6:
				std::cout << "Vous êtes dans la salle du trône.\n";
				std::cout << "Le trône du Roi Tresin surplombe cette immense salle. Des serviteurs s'affairent autour d'une immense table de banquet où tout le\nmonde ira dîner après le traditionnel feu d'artifice.\n";
				std::cout << "Vous repérez la place destinée au Roi, ainsi que celle destinée à la Princesse. Vous constatez avec bonheur que la place que l'on\nvous a assignée est en face de la sienne.\n";
				std::cout << "De délicieuses odeurs provenant des différents plats déposés sur la table vous titillent les narines.\n";
				if (std::find(objets_pris.begin(), objets_pris.end(), "gant") == objets_pris.end()) std::cout << "Un gant se trouve par terre, près du trône.\n";
				std::cout << "Une porte au sud mène vers les cuisines. Une autre porte à l'est mène vers la salle de bal.\n";
				break;
		}
	}

	else if (niveau == 2)
	{
		switch (num_salle)
		{
			case 0:
				std::cout << "Vous êtes sur la passerelle du Spacerunner.\n";
				std::cout << "La salle vous paraît très vide.\n";
				std::cout << "Le Lieutenant Detmer est assis en face de l'interface de pilotage au bout de la passerelle. Le Lieutenant Commandeur van Houten\nconsulte son tableau de bord tout près de vous tandis que le Professeur Callahan ";
				std::cout << "fait les cent pas.\n";
				std::cout << "Pour quitter la pièce, prenez l'ascenseur au sud.\n";
				break;

			case 1:
				std::cout << "Vous êtes dans l'ascenseur.\n";
				std::cout << "Vous êtes à l'étage " << num_etage_spacerunner;
				std::cout << ".\nÀ quel étage voulez-vous vous rendre ? [-1/0/1/2/3/4]\n";
				std::getline(std::cin, mdp);
				ascenseur(mdp);
				valeur_entree = true;
				break;

			case 2:
				std::cout << "Vous êtes dans le couloir de l'étage 3.\n";
				std::cout << "Une plaque en métal sur le mur au nord indique : 'QUARTIER DES OFFICIERS'.\n";
				std::cout << "Il y a deux portes à l'ouest et à l'est.\n";
				if (std::find(objets_pris.begin(), objets_pris.end(), "clé1") == objets_pris.end()) std::cout << "Vous distinguez un carré de métal sur le sol.\n";
				break;

			case 3:
				std::cout << "Vous êtes dans une salle de vie. Des portes se trouvent dans toutes les directions.\n";
				std::cout << "Dans cette pièce se trouvent quelques modules de loisirs.\n";
				std::cout << "Les portes sud est celle de votre chambre. Les portes nord et ouest mènent vers les chambres de Wong et van Houten, respectivement.\n";
				break;

			case 4:
				std::cout << "Vous êtes dans la chambre du Lieutenant Benjamin Wong.\n";
				std::cout << "La pièce est dans un grand désordre...\n";
				if (std::find(objets_pris.begin(), objets_pris.end(), "tube") == objets_pris.end())
				{
					std::cout << "Vous repérez près de sa couchette un tube d'antimatière en verre transparent.\n";
					std::cout << "Vous prenez note de le sanctionner pour non-respect des consignes de sécurité dès son retour de permission, mais vous vous dites\naussi que ce tube de rechange peut servir.\n";
				}
				break;

			case 5:
				std::cout << "Vous êtes dans la chambre du Lieutenant Commandeur Sugar van Houten. C'est très bien rangé, comme d'habitude.\n";
				std::cout << "La pièce est remplie d'effets personnels caractéristiques des habitants la planète Bételgeuse-1.\n";
				if (std::find(objets_pris.begin(), objets_pris.end(), "poudre") == objets_pris.end() && std::find(objets_pris.begin(), objets_pris.end(), "feuilles") == objets_pris.end()) std::cout << "Sur une étagère se trouvent les ingrédients nécessaires à la concoction d'une substance que les Bételgeusiens consomment souvent : la\npotion de Mère-Nature.\n";
				break;

			case 6:
				std::cout << "Vous êtes dans votre chambre !\n";
				std::cout << "Des insignes sont disposés sur une étagère. Des classeurs contenant des fichiers importants se trouvent dans une commode.\n";
				std::cout << "Une photo dédicacée de la princesse Roryn est posée sur votre bureau. Vous la regardez tristement.\n";
				break;

			case 7:
				std::cout << "Vous êtes dans une salle de vie. Des portes se trouvent dans toutes les directions.\n";
				std::cout << "Dans cette pièce se trouvent une table de poker et un placard rempli de spiritueux.\n";
				std::cout << "Les portes nord, sud et est mènent aux chambres de Detmer, Lawrence et Brett, respectivement.\n";
				break;

			case 8:
				std::cout << "Vous êtes dans le bureau du Lieutenant Brody Detmer.\n";
				std::cout << "Ce n'est pas très bien rangé. Une gamelle et de la nourriture pour chat traînent par terre.\n";
				std::cout << "Il n'y a, à première vue, rien qui ne soit digne d'intérêt dans cette salle.\n";
				break;

			case 9:
				std::cout << "Vous êtes dans le bureau du Lieutenant Edgar Lawrence.\n";
				std::cout << "Ce bureau est un bazar indescriptible...\n";
				break;

			case 10:
				std::cout << "Vous êtes dans le bureau du Lieutenant Amelia D. Brett.\n";
				std::cout << "Son bureau est impeccable. Un grand atlas de la Terre est posé sur la table.\n";
				if (std::find(objets_pris.begin(), objets_pris.end(), "carte") == objets_pris.end()) std::cout << "Une carte holographique de l'espace illumine la pièce.\n";
				break;

			case 11:
				std::cout << "Vous êtes dans le couloir de l'étage 2.\n";
				std::cout << "Une plaque en métal sur le mur au nord indique : 'ESPACES DE VIE DES SOLDATS'.\n";
				std::cout << "Il y a deux portes à l'ouest et à l'est.\n";
				break;

			case 12:
				std::cout << "Vous êtes dans le dortoir des Soldats.\n";
				std::cout << "Cette pièce est immense et remplie de lits superposés et de casiers. Vous trouverez peut-être quelque chose d'intéressant...\n";
				break;

			case 13:
				std::cout << "Vous êtes dans la salle d'eau commune des Soldats.\n";
				if (acces_femmes) std::cout << "Les deux salles d'eau sont ouvertes.\n";
				else std::cout << "Celle des hommes est ouverte, mais celle des femmes et verrouillée et c'est Sugar qui a la clé.\n";
				break;

			case 14:
				std::cout << "Vous êtes dans le couloir de l'étage 1.\n";
				std::cout << "Une plaque en métal sur le mur au nord indique : 'SALLES COMMUNES'.\n";
				std::cout << "Il y a deux portes à l'ouest et à l'est.\n";
				break;

			case 15:
				std::cout << "Vous êtes dans le réfectoire.\n";
				std::cout << "La salle est immense avec des murs blancs et du mobilier métalisé. Quelques restes de nourriture trainent... Vous vous dites que vos Soldats sont très mal-élevés !\n";
				std::cout << "Une porte en fer à l'ouest mène vers les cuisines.\n";
				break;

			case 16:
				std::cout << "Vous êtes dans les cuisines.\n";
				std::cout << "La salle est petite et sombre. Les ustensiles sont propres et rangés à leur place.\n";
				std::cout << "Le réfrigérateur est branché.\n";
				std::cout << "Pour sortir, prenez la porte est.\n";
				break;

			case 17:
				std::cout << "Vous êtes dans la salle polyvalente, le lieu où vous faites vos discours aux Soldats et préparez toutes vos opérations.\n";
				std::cout << "Dans cette salle se trouvent divers objets et, plus étonnant encore, un four à micro-ondes.\n";
				std::cout << "Pour sortir, prenez la porte ouest.\n";
				break;

			case 18:
				std::cout << "Vous êtes dans le couloir de l'étage 0.\n";
				std::cout << "Une plaque en métal sur le mur au nord indique : 'INFIRMERIE ET ARMEMENT'.\n";
				std::cout << "Il y a deux portes à l'ouest et à l'est.\n";
				break;

			case 19:
				std::cout << "Vous êtes dans l'infirmerie du Professeur Corbin Callahan Jr.\n";
				std::cout << "Sur une table se trouve des soins de première nécessité et un coffre-fort. Pour l'ouvrir, il faut taper un code.\n";
				std::cout << "Au nord se trouvent les dortoirs rattachés à l'infirmerie. À l'est se trouve le couloir.\n";
				if (!coffre_ouvert)
				{
					std::cout << "Le coffre fort affiche le message suivant : 'Veuillez entrer le mot de passe'.\n";
					std::getline(std::cin, mdp);
					if (mdp == "noiamyourfather")
					{
						std::cout << "'Le mot de passe est correct'.\n\n";
						std::cout << "Le coffre-fort du Professeur Callahan est ouvert !\n";
						coffre_ouvert = true;
					}
					else std::cout << "'Le mot de passe est incorrect'.\n";
					valeur_entree = true;
				}
				break;

			case 20:
				std::cout << "Vous êtes dans le dortoir de l'infirmerie.\n";
				std::cout << "Des lits sont disposés contre les murs. Ils sont l'air confortables.\n";
				std::cout << "Une lampe à la lumière douce et apaisante éclaire la pièce. Vous vous remémorez les semaines que vous y avez passées alité, victime\ndu syndrome des Sauts Froids, avec le Professeur et Roryn à votre chevet.\n";
				break;

			case 21:
				std::cout << "Vous êtes dans la salle des armes.\n";
				std::cout << "C'est ici que sont entreposées toutes les armes à feu que les Soldats du Spacerunner utilisent en combat, ainsi que des munitions.\n";
				std::cout << "Il y a des fusils à photons et des pistolets laser.\n";
				break;

			case 22:
				std::cout << "Vous êtes dans la salle d'armement des missiles.\n";
				std::cout << "Les missiles atomiques du Spacerunner sont préparés dans cette salle et les obus sont directement expédiés aux canons du vaisseau\ngrêce à des tuyaux sous pression.\n";
				std::cout << "La mise à feu est quant à elle ordonnée par les officiers depuis la passerelle.\n";
				if (std::find(objets_pris.begin(), objets_pris.end(), "pied-de-biche") == objets_pris.end())
				{
					std::cout << "Vous entendez un feulement. Vous vous retournez brusquement et découvrez Félicie, le chat du Lieutenant Detmer.\n";
					std::cout << "Vous détestez Félicie. Elle passe ses journées à manger, à se cacher dans des conduits ou à griffer vos Soldats.\n";
					std::cout << "L'animal tient un objet métallique entre ses pattes.\n";
				}
				break;

			case 23:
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
				if (std::find(objets_pris.begin(), objets_pris.end(), "couvercle") == objets_pris.end()) std::cout << "La première étape consiste à enlever le couvercle du compartiment où est stockée l'antimatière.\n";
				break;
		}
	}

	else if (niveau == 3)
	{
		/*switch (num_salle)
		{

		}*/
		std::cout << "To do.";
	}
}

void ascenseur(std::string etage)
{
	int etage_temp;
	try
	{
		etage_temp = stoi(etage);
	}
	catch (const std::exception&) // stoi échoue si on tape autre chose qu'un nombre
	{
		etage_temp = -2;
	}

	if (niveau == 2)
	{
		// A vérifier
		if (etage_temp > -2 && etage_temp < 5)
		{
			if (etage_temp == num_etage_spacerunner) std::cout << "Vous êtes à cet étage ! (Entrer la commande 'regarder' pour recommencer)\n";
			else
			{
				num_etage_spacerunner = etage_temp;
				std::cout << "L'ascenseur démarre...\nVous êtes arrivé à l'étage " << num_etage_spacerunner;
			}
		}
		else { std::cout << "Cet étage n'existe pas ! (Entrer la commande 'regarder' pour recommencer)\n"; }
	}
}

void afficher_examiner(std::string nom)
{
	if (nom.empty()) { std::cout << "Je ne sais pas quel objet je dois examiner...\n"; }
	else
	{
		if (std::find(inventaire.begin(), inventaire.end(), nom) != inventaire.end())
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


	/*else if (nom == "chocolat" && chocolat) { std::cout << "C'est un chocolat de la marque 'Cocoa Delight' emballé dans du papier doré.\n"; }
	else if (nom == "cle" && cle) { std::cout << "C'est une petite clé en bronze oxydée.\n"; }
	else if (nom == "journal" && journal) { std::cout << "C'est un exemplaire du journal quotidien d'Iota Mira datant du mois dernier. La Une est : 'La Princesse héritière Roryn et le\nCommandant Lance Meredith des Uniformes rouges se sont fiancés !'\n"; }
	else if (nom == "gant" && gant) { std::cout << "C'est un gant de bal en velours bleu nuit assorti à la robe que porte Roryn.\n"; }
	else if (nom == "cle1" && cle1) { std::cout << "C'est une clé magnétique, avec un '1' inscrit dessus, mais vous ne vous souvenez plus quelle porte elle est censée ouvrir.\n"; }
	else if (nom == "cle2" && cle2) { std::cout << "C'est une clé magnétique, avec un '2' inscrit dessus. C'est celle d'une salle de vie du quartier des officiers.\n"; }
	else if (nom == "cle3" && cle3) { std::cout << "C'est une clé magnétique, avec un '3' inscrit dessus. C'est celle du bureau de l'Ingénieur Benjamin Wong.\n"; }
	else if (nom == "cle4" && cle4) { std::cout << "C'est une clé magnétique, avec un '4' inscrit dessus. C'est celle de la salle d'eau des femmes.\n"; }
	else if (nom == "tube" && tube) { std::cout << "C'est un tube d'antimatière.\n"; }
	else if (nom == "bol" && bol) { std::cout << "C'est un bol en céramique blanc.\n"; }
	else if (nom == "poudre" && poudre) { std::cout << "C'est une poudre blanche un peu suspecte. Un ingrédient de la potion de Mère-Nature.\n"; }
	else if (nom == "feuilles" && feuilles) { std::cout << "Ce sont des feuilles noires séchées. Un ingrédient de la potion de Mère-Nature.\n"; }
	else if (nom == "eau" && eau) { std::cout << "C'est une bouteille d'eau.\n"; }
	else if (nom == "note1" && note1) { std::cout << "C'est une note manuscrite. Vous reconnaissez votre écriture, mais vous ne vous souvenez pas quand vous l'avez rédigée. (Taper la commande 'utiliser' pour lire)\n"; }
	else if (nom == "note2" && note2) { std::cout << "C'est une note manuscrite. Vous reconnaissez l'écriture du Professeur Callahan. (Taper la commande 'utiliser' pour lire)\n"; }
	else if (nom == "carte" && carte) { std::cout << "C'est une carte holographique en temps réel de la galaxie. Indispensable si l'on voyage en vitesse supralumique.\n"; }
	else if (nom == "serviette" && serviette) { std::cout << "C'est une serviette de bain.\n"; }
	else if (nom == "liste" && liste) { std::cout << "C'est une liste d'ingrédients. (Taper la commande 'utiliser' pour lire)\n"; }
	else if (nom == "pied-de-biche" && pied_de_biche) { std::cout << "C'est un pied-de-biche.\n"; }
	else if (nom == "pain" && pain) { std::cout << "C'est du pain un peu rassis.\n"; }
	else if (nom == "poulpe" && poulpe) { std::cout << "C'est un tentacule de poulpe.\n"; }
	else if (nom == "dossiers" && dossiers) { std::cout << "Ce sont les dossiers médicaux des six officiers du Spacerunner, rédigés par Corbin Callahan Jr. (Taper la commande 'utiliser' pour lire)\n"; }
	else if (nom == "potion" && potion) { std::cout << "C'est de la potion de Mère-Nature contenue dans un bol.\n"; }
	else if (nom == "pistolet" && pistolet) { std::cout << "C'est un pistolet laser. Très léger et très pratique.\n"; }
	else if (nom == "couvercle" && couvercle) { std::cout << "C'est le couvercle du compartiment des tubes d'antimatière du moteur supralumique.\n"; }
	else { std::cout << "Il n'y a pas de '" << nom << "' dans l'inventaire.\n"; }*/
}

void afficher_intro()
{
	// Texte qui s'affiche si on demande à lire l'introduction
	std::cout << "L'action se passe dans le futur, en an 100 000 apr. J.-C.\n\n";
	std::cout << "Les hommes ont conquis la Voie Lactée grâce à l'invention du moteur à vitesse supralumique.\n";
	std::cout << "Ils ne trouvèrent pas de civilisations extraterrestres, mais ils fondèrent des colonies sur des exoplanètes terraformées\npartout dans la galaxie.\n";
	std::cout << "La majorité des planètes habitées, dont la Terre, sont membres de l'Organisation des Planètes Unies (OPU), qui est chargée de\nmaintenir la paix dans la Voie Lactée.\n";
	std::cout << "Les soldats de sa branche armée s'appellent les 'Uniformes rouges' et ils sont entièrement dévoués à sa cause.\n";
	std::cout << "Vous incarnez Lance Meredith, un commandant Uniforme rouge à la tête de son propre vaisseau spatial, le 'Spacerunner'.\n";
	std::cout << "Vous et vos amis (les deux officiers Sugar van Houten et Brody Detmer, ainsi que le professeur Corbin Callahan Jr.), membres de\nvotre équipage, profitez d'une permission pour fêter le Nouvel An dans le système stellaire\nIota Mira.\n";
	std::cout << "Votre voyage interstellaire s'est déroulé sans encombre. Le Spacerunner est à présent amarré au spatioport de la planète-capitale,\nIota Mira I.\n";
	std::cout << "Il est 22h00 (heure locale) quand un serviteur du palais royal annonce votre venue. Dans les jardins, la fête a déjà commencé et tous\nles nobles d'Iota Mira sont présents.\n";
	std::cout << "Vos amis se precipitent vers le buffet, mais vous décidez de ne pas les suivre.\n";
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
	std::cout << "En temps que Commandant du Spacerunner, vous dirigez en temps normal une armée entière d'Uniformes rouges, dont les grades vont du\nsimple Soldat au Lieutenant Commandeur.\n";
	std::cout << "En cette période de permission, seules quatre personnes sont restées à bord : vous, votre Numéro Deux (le Lieutenant Commandeur\nvan Houten), le pilote (le Lieutenant Detmer) ";
	std::cout << "et un civil, le Professeur Callahan, qui est le médecin de l'équipage.\n";
	std::cout << "Vous prenez l'ascenceur et vous vous rendez tous ensemble au dernier étage : la passerelle.\n";
	std::cout << "Callahan s'assoie sur un siège passager, tandis que Detmer s'installe au poste de pilotage.\n";
	std::cout << "D'ordinaire, Van Houten est chargée d'ordonner la mise à feu des missiles à protons, de transmettre vos ordres aux Uniformes rouges\nqui ne sont pas sur la passerelle ";
	std::cout << "et de vous renseigner sur l'environnement spatial.\n";
	std::cout << "Exceptionnellement, elle s'occupe également des machines du vaisseau.\n";
	std::cout << "- Van Houten, lancez une analyse moléculaire de l'espace environnant.\n";
	std::cout << "- Commandant, il y a des résidus d'antimatière consécutifs à un voyage supralumique aux coordonnées suivantes.\n";
	std::cout << "Elle vous montre une zone du ciel sur une interface numérique.\n";
	std::cout << "- Ces résidus sont là depuis une vingtaine de minutes, Commandant.\n";
	std::cout << "- Ce sont eux ! Ah, le monstre ! Il va me le payer !\n";
	std::cout << "- Le mouvement des particules montrent que le vaisseau s'est dirigé vers le système stellaire Scaroid.\n";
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

void afficher_inventaire(std::string nom)
{
	if (inventaire.empty())
	{
		std::cout << "L'inventaire est vide.\n";
	}
	/*if (!bol && !carte && !chocolat && !cle && !cle1 && !cle2 && !cle3 && !cle4 && !couvercle && !dossiers && !eau && !feuilles && !gant && !journal && !liste && !note1 && !note2 && !pain && !pied_de_biche && !pistolet && !potion && !poudre && !poulpe && !serviette && !tube)
	{
		std::cout << "L'inventaire est vide.\n";
	}*/
	else
	{
		std::cout << "Inventaire :\n";
		for (std::string objet : inventaire)
		{
			std::cout << "- " << objet << "\n";
		}
		/*std::cout << "Inventaire :\n";
		if (bol) { std::cout << "- bol\n"; }
		if (carte) { std::cout << "- carte\n"; }
		if (chocolat) { std::cout << "- chocolat\n"; }
		if (cle) { std::cout << "- clé\n"; }
		if (cle1) { std::cout << "- clé1\n"; }
		if (cle2) { std::cout << "- clé2\n"; }
		if (cle3) { std::cout << "- clé3\n"; }
		if (cle4) { std::cout << "- clé4\n"; }
		if (couvercle) { std::cout << "- couvercle\n"; }
		if (dossiers) { std::cout << "- dossiers\n"; }
		if (eau) { std::cout << "- eau\n"; }
		if (feuilles) { std::cout << "- feuilles\n"; }
		if (gant) { std::cout << "- gant\n"; }
		if (journal) { std::cout << "- journal\n"; }
		if (liste) { std::cout << "- liste\n"; }
		if (note1) { std::cout << "- note1\n"; }
		if (note2) { std::cout << "- note2\n"; }
		if (pain) { std::cout << "- pain\n"; }
		if (pied_de_biche) { std::cout << "- pied-de-biche\n"; }
		if (pistolet) { std::cout << "- pistolet\n"; }
		if (potion) { std::cout << "- potion\n"; }
		if (poudre) { std::cout << "- poudre\n"; }
		if (poulpe) { std::cout << "- poulpe\n"; }
		if (serviette) { std::cout << "- serviette\n"; }
		if (tube) { std::cout << "- tube\n"; }*/
	}
}

void afficher_dossier(std::string dossier)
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
		std::cout << "NATIONALITÉ : Terrienne (Amzricaine)\n";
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
		std::cout << "PROFESSION À BORD DU SPACERUNNER : Timonnier\n";
		std::cout << "COMPTE-RENDU DE LA DERNIÈRE VISITE MÉDICALE : Apte au combat. RAS.\n";
	}
	else { std::cout << "Ce dossier n'existe pas !\n"; }
}