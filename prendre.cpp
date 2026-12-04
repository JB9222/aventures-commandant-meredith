#include "affichage.h"
#include "global.h"
#include "prendre.h"

//Coder la prise d'objets

void prendre_default()
{
	std::cout << "Il n'y a pas d'objet à prendre dans cette pièce.\n";
}

void prendre()
{
	if (niveau == 1)
	{
		switch (num_salle)
		{
			case 3:
				if (std::find(objets_pris.begin(), objets_pris.end(), "clé") != objets_pris.end()) prendre_default();
				else
				{
					std::cout << "Vous vous baissez et prenez la clé qui se trouve sous le canapé.\n";
					objets_pris.push_back("clé");
					inventaire.push_back("clé");
				}
				break;

			case 4:
				if (std::find(objets_pris.begin(), objets_pris.end(), "journal") != objets_pris.end()) prendre_default();
				else
				{
					std::cout << "Vous prenez le premier journal qui se trouve sur la pile.\n";
					objets_pris.push_back("journal");
					inventaire.push_back("journal");
				}
				break;

			case 6:
				if (std::find(objets_pris.begin(), objets_pris.end(), "gant") != objets_pris.end()) prendre_default();
				else
				{
					std::cout << "Vous prenez le gant qui est posé près du trône du Roi Tresin.\n";
					objets_pris.push_back("gant");
					inventaire.push_back("gant");
				}
				break;

			default:
				prendre_default();
				break;
		}
	}

	else if (niveau == 2)
	{
		switch (num_salle)
		{
			case 2:
				if ((std::find(objets_pris.begin(), objets_pris.end(), "clé1") != objets_pris.end())) prendre_default();
				else
				{
					std::cout << "Vous trouvez une clé magnétique avec un '1' marqué dessus.\n";
					objets_pris.push_back("clé1");
					inventaire.push_back("clé1");
				}
				break;

			case 4:
				if ((std::find(objets_pris.begin(), objets_pris.end(), "tube") != objets_pris.end())) prendre_default();
				else
				{
					std::cout << "Vous prenez délicatement le tube d'antimatière.\n";
					objets_pris.push_back("tube");
					inventaire.push_back("tube");
				}
				break;

			case 5:
				if (std::find(objets_pris.begin(), objets_pris.end(), "poudre") == objets_pris.end() && std::find(objets_pris.begin(), objets_pris.end(), "feuilles") == objets_pris.end())
				{
					std::cout << "Vous prenez de la poudre et des feuilles sur l'étagère.\n";
					objets_pris.push_back("poudre");
					inventaire.push_back("poudre");
					objets_pris.push_back("feuilles");
					inventaire.push_back("feuilles");
				}
				else prendre_default();
				break;

			case 6:
				if (std::find(inventaire.begin(), inventaire.end(), "note1") != inventaire.end()) prendre_default();
				else
				{
					std::cout << "Une petite note écrite de votre main vous intrigue. Vous la saisissez.\n";
					inventaire.push_back("note1");
				}
				break;

			case 8:
				if (std::find(objets_pris.begin(), objets_pris.end(), "eau") != objets_pris.end()) prendre_default();
				else
				{
					std::cout << "Vous prenez une bouteille d'eau.\n";
					objets_pris.push_back("eau");
					inventaire.push_back("eau");
				}
				break;

			case 9:
				if (std::find(objets_pris.begin(), objets_pris.end(), "clé3") != objets_pris.end()) prendre_default();
				else
				{
					std::cout << "En fouillant dans les affaires désordonnées, vous trouvez une clé magnétique avec un '3' marqué dessus.\n";
					std::cout << "Vous vous demandez ce qu'elle fait ici avant de vous souvenir que l'un de vos officiers, le Lieutenant Wong, a perdu la clé de sa\nchambre juste avant son départ en permission.\n";
					objets_pris.push_back("clé3");
					inventaire.push_back("clé3");
				}
				break;

			case 10:
				if (std::find(objets_pris.begin(), objets_pris.end(), "carte") != objets_pris.end()) prendre_default();
				else
				{
					std::cout << "Vous débranchez la carte holographique et la prenez avec vous.\n";
					objets_pris.push_back("carte");
					inventaire.push_back("carte");
				}
				break;

			case 12:
				if (std::find(objets_pris.begin(), objets_pris.end(), "serviette") != objets_pris.end()) prendre_default();
				else
				{
					std::cout << "Vous constatez avec désarroi que beaucoup d'effets personnels n'ont pas été rangés dans les casiers avant les départs en permission.\n";
					std::cout << "En fouillant sous les lits superposés, vous trouvez une serviette de bain.\n";
					objets_pris.push_back("serviette");
					inventaire.push_back("serviette");
				}
				break;

			case 13:
				if (acces_femmes && std::find(objets_pris.begin(), objets_pris.end(), "clé2") == objets_pris.end())
				{
					std::cout << "En inspectant les cabines de douche des femmes, vous trouvez une clé magnétique avec un '2' marqué dessus.\n";
					std::cout << "Mais qu'est-ce que ça fait là ??\n";
					objets_pris.push_back("clé2");
					inventaire.push_back("clé2");
				}
				else prendre_default();
				break;

			case 15:
				if (std::find(objets_pris.begin(), objets_pris.end(), "pain") != objets_pris.end()) std::cout << "La nourriture qui traîne est immengeable.\n";
				else
				{
					std::cout << "Vous trouvez un quignon de pain.\n";
					objets_pris.push_back("pain");
					inventaire.push_back("pain");
				}
				break;

			case 16:
				if (std::find(objets_pris.begin(), objets_pris.end(), "poulpe") != objets_pris.end()) std::cout << "Vous ouvrez le réfrigérateur, mais vous le refermez aussitôt car vous réalisez que vous avez déjà pris un tentacule de poulpe.\n";
				else
				{
					std::cout << "Vous ouvrez le réfrigérateur. Les seules nourritures qui restent sont des tentacules de poulpe. Vous n'en mangez jamais car vous\ntrouvez ça infect.\n";
					std::cout << "Vous prenez un tentacule et laissez le reste en place.\n";
					objets_pris.push_back("poulpe");
					inventaire.push_back("poulpe");
				}
				break;

			case 17:
				std::cout << "Vous trouvez des brouillons de discours, un drapeau de l'OPU, un planisphère et quelques plans de bataille, mais votre intuition vous\ndit que ces objets vous seront inutiles.\n";
				break;

			case 19:
				if (coffre_ouvert)
				{
					if (std::find(inventaire.begin(), inventaire.end(), "dossiers") == inventaire.end())
					{
						std::cout << "Dans le coffre-fort se trouvent divers médicaments pouvant provoquer de fortes dépendances, ainsi que les dossiers médicaux de tous les passagers du Spacerunner.\n";
						std::cout << "Vos prenez les dossiers médicaux des officiers et laissez le reste.\n";
						inventaire.push_back("dossiers");
					}
					else std::cout << "Il ne vaut mieux pas trop toucher aux affaires du Professeur. Il risque de s'en apercevoir.\n";
				}
				else std::cout << "Le coffre-fort est fermé.\n";
				break;

			case 20:
				if (std::find(inventaire.begin(), inventaire.end(), "note2") != inventaire.end()) prendre_default();
				else
				{
					std::cout << "En fouillant dans le dortoir, vous trouvez une feuille de bloc-note.\n";
					inventaire.push_back("note2");
				}
				break;

			case 21:
				if (std::find(objets_pris.begin(), objets_pris.end(), "pistolet") != objets_pris.end()) std::cout << "Vous êtes déjà armé !\n";
				else
				{
					std::cout << "Vous prenez un pistolet laser parce que cette arme est cool.\n";
					std::cout << "(Et aussi parce que vous éprouvez une aversion totale pour les fusils à photons depuis votre entraînement militaire infernal à\nl'Académie des Uniformes Rouges...)\n";
					objets_pris.push_back("pistolet");
					inventaire.push_back("pistolet");

					// Si la carte et la potion ont déjà été données, plus rien n'empêche le décollage
					bool carte_donnee = std::find(objets_pris.begin(), objets_pris.end(), "carte") != objets_pris.end() && std::find(inventaire.begin(), inventaire.end(), "carte") == inventaire.end();
					bool potion_donnee = std::find(objets_pris.begin(), objets_pris.end(), "potion") != objets_pris.end() && std::find(inventaire.begin(), inventaire.end(), "potion") == inventaire.end();
					if (carte_donnee && potion_donnee)
					{
						std::cout << "Le Spacerunner peut (enfin) décoller. Parlez au pilote pour enclencher la procédure.\n";
						decollage_possible = true;
					}
				}
				break;

			case 22:
				if (std::find(objets_pris.begin(), objets_pris.end(), "pied-de-biche") != objets_pris.end())
				{
					std::cout << "Félicie s'est faufilée dans un conduit trop étroit pour que vous puissiez passer.\n";
					std::cout << "Vous pouvez dire adieu à votre morceau de pain...\n";
				}
				else
				{
					if (chat_parti)
					{
						std::cout << "Vous prenez un pied-de-biche.\n";
						objets_pris.push_back("pied-de-biche");
						inventaire.push_back("pied-de-biche");
					}
					else
					{
						std::cout << "Vous essayez de prendre l'objet que garde jalousement Félicie, mais elle fait le gros-dot et se montre menaçante.\n";
						std::cout << "Vous n'insistez pas.\n";
					}
				}
				break;

			case 23:
				if (couvercle_debloque)
				{
					if (std::find(objets_pris.begin(), objets_pris.end(), "couvercle") != objets_pris.end()) prendre_default();
					else
					{
						std::cout << "Vous retirez le couvercle sans effort.\n";
						std::cout << "Vous constatez qu'un des dix tubes d'antimatière dans le compartiment est endommagé.\n";
						std::cout << "Heureusment, les dégâts ne sont pas importants et il n'y a donc pas de danger, mais le moteur supralumique ne fonctionnera pas tant\nque le tube ne sera pas remplacé.\n";
						std::cout << "Les dégâts ne sont pas dus à l'usure et vous privilégiez la piste du sabotage.\n";
						objets_pris.push_back("couvercle");
						inventaire.push_back("couvercle");
					}
				}
				else
				{
					std::cout << "Vous essayez de retirer le couvercle du compartiment en utilisant la technique que le Lieutenant Wong vous a montrée.\n";
					std::cout << "Malgré vos efforts, le couvercle ne bouge pas d'un pouce.\n";
					std::cout << "Il semble être coincé.\n";
				}
				break;

			default:
				prendre_default();
				break;
		}
	}

	else if (niveau == 3)
	{
		/*switch (num_salle)
		{

		}*/
		std::cout << "To do";
	}
}