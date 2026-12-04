#include "affichage.h"
#include "global.h"
#include "prendre.h"
#include "utiliser.h"

// Prise d'objets dans la salle où se trouve le joueur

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
				if (deja_pris("clé")) prendre_default();
				else
				{
					std::cout << "Vous vous baissez et prenez la clé qui se trouve sous le canapé.\n";
					ramasser("clé");
				}
				break;

			case 4:
				if (deja_pris("journal")) prendre_default();
				else
				{
					std::cout << "Vous prenez le premier journal qui se trouve sur la pile.\n";
					ramasser("journal");
				}
				break;

			case 6:
				if (deja_pris("gant")) prendre_default();
				else
				{
					std::cout << "Vous prenez le gant qui est posé près du trône du Roi Tresin.\n";
					ramasser("gant");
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
				if (deja_pris("clé1")) prendre_default();
				else
				{
					std::cout << "Vous trouvez une clé magnétique avec un '1' marqué dessus.\n";
					ramasser("clé1");
				}
				break;

			case 4:
				if (deja_pris("tube")) prendre_default();
				else
				{
					std::cout << "Vous prenez délicatement le tube d'antimatière.\n";
					ramasser("tube");
				}
				break;

			case 5:
				if (!deja_pris("poudre") && !deja_pris("feuilles"))
				{
					std::cout << "Vous prenez de la poudre et des feuilles sur l'étagère.\n";
					ramasser("poudre");
					ramasser("feuilles");
				}
				else prendre_default();
				break;

			case 6:
				if (possede("note1")) prendre_default();
				else
				{
					std::cout << "Une petite note écrite de votre main vous intrigue. Vous la saisissez.\n";
					inventaire.push_back("note1");
				}
				break;

			case 8:
				if (deja_pris("eau")) prendre_default();
				else
				{
					std::cout << "Vous prenez une bouteille d'eau.\n";
					ramasser("eau");
				}
				break;

			case 9:
				if (deja_pris("clé3")) prendre_default();
				else
				{
					std::cout << "En fouillant dans les affaires désordonnées, vous trouvez une clé magnétique avec un '3' marqué dessus.\n";
					std::cout << "Vous vous demandez ce qu'elle fait ici avant de vous souvenir que l'un de vos officiers, le Lieutenant Wong, a perdu la clé de sa\nchambre juste avant son départ en permission.\n";
					ramasser("clé3");
				}
				break;

			case 10:
				if (deja_pris("carte")) prendre_default();
				else
				{
					std::cout << "Vous débranchez la carte holographique et la prenez avec vous.\n";
					ramasser("carte");
				}
				break;

			case 12:
				if (deja_pris("serviette")) prendre_default();
				else
				{
					std::cout << "Vous constatez avec désarroi que beaucoup d'effets personnels n'ont pas été rangés dans les casiers avant les départs en permission.\n";
					std::cout << "En fouillant sous les lits superposés, vous trouvez une serviette de bain.\n";
					ramasser("serviette");
				}
				break;

			case 13:
				if (acces_femmes && !deja_pris("clé2"))
				{
					std::cout << "En inspectant les cabines de douche des femmes, vous trouvez une clé magnétique avec un '2' marqué dessus.\n";
					std::cout << "Mais qu'est-ce que ça fait là ??\n";
					ramasser("clé2");
				}
				else prendre_default();
				break;

			case 15:
				if (deja_pris("pain")) std::cout << "La nourriture qui traîne est immangeable.\n";
				else
				{
					std::cout << "Vous trouvez un quignon de pain.\n";
					ramasser("pain");
				}
				break;

			case 16:
				if (deja_pris("poulpe")) std::cout << "Vous ouvrez le réfrigérateur, mais vous le refermez aussitôt car vous réalisez que vous avez déjà pris un tentacule de poulpe.\n";
				else
				{
					std::cout << "Vous ouvrez le réfrigérateur. Les seules nourritures qui restent sont des tentacules de poulpe. Vous n'en mangez jamais car vous\ntrouvez ça infect.\n";
					std::cout << "Vous prenez un tentacule et laissez le reste en place.\n";
					ramasser("poulpe");
				}
				break;

			case 17:
				std::cout << "Vous trouvez des brouillons de discours, un drapeau de l'OPU, un planisphère et quelques plans de bataille, mais votre intuition vous\ndit que ces objets vous seront inutiles.\n";
				break;

			case 19:
				if (coffre_ouvert)
				{
					if (!possede("dossiers"))
					{
						std::cout << "Dans le coffre-fort se trouvent divers médicaments pouvant provoquer de fortes dépendances, ainsi que les dossiers médicaux de tous les passagers du Spacerunner.\n";
						std::cout << "Vous prenez les dossiers médicaux des officiers et laissez le reste.\n";
						inventaire.push_back("dossiers");
					}
					else std::cout << "Il ne vaut mieux pas trop toucher aux affaires du Professeur. Il risque de s'en apercevoir.\n";
				}
				else std::cout << "Le coffre-fort est fermé.\n";
				break;

			case 20:
				if (possede("note2")) prendre_default();
				else
				{
					std::cout << "En fouillant dans le dortoir, vous trouvez une feuille de bloc-note.\n";
					inventaire.push_back("note2");
				}
				break;

			case 21:
				if (deja_pris("pistolet")) std::cout << "Vous êtes déjà armé !\n";
				else
				{
					std::cout << "Vous prenez un pistolet laser parce que cette arme est cool.\n";
					std::cout << "(Et aussi parce que vous éprouvez une aversion totale pour les fusils à photons depuis votre entraînement militaire infernal à\nl'Académie des Uniformes Rouges...)\n";
					ramasser("pistolet");

					// Si la carte et la potion ont déjà été données, plus rien n'empêche le décollage
					if (carte_et_potion_donnees())
					{
						std::cout << "Le Spacerunner peut (enfin) décoller. Parlez au pilote pour enclencher la procédure.\n";
						decollage_possible = true;
					}
				}
				break;

			case 22:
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
				break;

			case 23:
				if (couvercle_debloque)
				{
					if (deja_pris("couvercle")) prendre_default();
					else
					{
						std::cout << "Vous retirez le couvercle sans effort.\n";
						std::cout << "Vous constatez qu'un des dix tubes d'antimatière dans le compartiment est endommagé.\n";
						std::cout << "Heureusement, les dégâts ne sont pas importants et il n'y a donc pas de danger, mais le moteur supralumique ne fonctionnera pas tant\nque le tube ne sera pas remplacé.\n";
						std::cout << "Les dégâts ne sont pas dus à l'usure et vous privilégiez la piste du sabotage.\n";
						ramasser("couvercle");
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
		std::cout << "To do";
	}
}
