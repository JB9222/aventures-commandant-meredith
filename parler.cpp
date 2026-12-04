#include "affichage.h"
#include "global.h"
#include "parler.h"

void moteur()
{
	std::cout << "Vous annoncez à votre équipage que vous avez réparé le moteur.\n";
	std::cout << "- Nous pouvons donc décoller ? demande Callahan Jr..\n";
	std::cout << "- Nous décollons maintenant, Professeur. Lieutenant Detmer, enclenchez la procédure de décollage. Attachez tous vos ceintures.\n";
	std::cout << "- Attendez ! s'écrient vos deux officiers.\n";
	std::cout << "- J'ai besoin de la carte holographique pour me repérer dans l'espace. C'est difficile quand Amelia n'est pas là... dit le Lieutenant Detmer\n";
	std::cout << "- Je suis à cours de potion de Mère-Nature, Commandant ! Il me faut de nouvelles réserves. On ne sait jamais !\n";
	std::cout << "- Je peux aller chercher la carte tout de suite, mais je ne connais pas tous les ingrédients de la potion...\n";
	std::cout << "Le Professeur Callahan vous fait signe de venir le voir.\n";
	remonte_passerelle = true;
}

void parler_default()
{
	std::cout << "Il n'y a personne à qui parler.\n";
}

void parler()
{
	if (niveau == 1)
	{
		switch (num_salle)
		{
			case 0:
				std::cout << "L'homme qui vous faisait signe va à votre rencontre. Vous reconnaissez immédiatement un de vos amis de l'Académie des Uniformes\nrouges, James Rushford.\n";
				std::cout << "- Salut Lance ! Comment ça va depuis le temps ?\n";
				std::cout << "- Salut James ! Je vais très bien merci. Je suis étonné de te voir ici ! Toi aussi tu es en permission ?\n";
				std::cout << "- Oui. Je suis venu avec ma compagne pour voir le feu d'artifice. Il paraît qu'il sera grandiose cette année.\n";
				std::cout << "- J'espère bien ! Est-ce que tu n'aurais pas vu Roryn, par hasard ?\n";
				std::cout << "- Non, elle n'est pas encore arrivée. Elle est peut-être dans ses appartements. Félicitations pour vos fiançailles, au passage.\n";
				std::cout << "- Merci, James. Je vais la chercher. À tout à l'heure !\n";
				std::cout << "- À tout à l'heure, Lance !\n";
				break;

			case 1:
				std::cout << "Les danseurs vous font comprendre qu'ils n'aimeraient pas être dérangés.\n";
				break;

			case 3:
				std::cout << "Vous essayez de réveiller le commis de cuisine, en vain.\n";
				std::cout << "Il semble être plongé dans un profond sommeil.\n";
				std::cout << "C'est alors qu'un reportage télévisé attire votre attention :\n";
				std::cout << "- Le mystère reste entier une semaine après la disparition de la Princesse Mae d'Alioth IV.\n";
				std::cout << "Cette triste nouvelle ravive vos craintes concernant Roryn...\n";
				break;

			case 4:
				std::cout << "Il n'y a personne à qui parler. Sauf si vous voulez vous faire repérer...\n";
				break;

			case 5:
				if (!princesse)
				{
					std::cout << "Roryn se lève et vous embrasse tendrement :\n";
					std::cout << "- Lance ! Je suis si heureuse de te voir ! Comment vas-tu ?\n";
					std::cout << "- Je vais très bien, ma chère. J'ai obtenu une permission de deux semaines et j'ai l'intention de les passer avec toi.\n";
					std::cout << "- Oh, Lance... Tu es inquiet pour moi à cause de la disparition des douze princesses ? Ne t'en fais pas pour moi. Le palais est un\nlieu sûr et mon garde du corps est toujours là en cas de problème. Au fait, que penses-tu de ma nouvelle robe ?\n";
					std::cout << "- Je la trouve magnifique.\n";
					std::cout << "Elle vous embrasse à nouveau. Vous avez dû beaucoup lui manquer !\n";
					std::cout << "- Mes amis du Spacerunner sont dans les jardins. Veux-tu aller les voir ? Sugar a hâte de faire ta connaissance.\n";
					std::cout << "- Oui, Lance ! Mais j'ai bêtement oublié un de mes gants dans la salle du trône. Peux-tu aller le chercher le temps que je rectifie\nmon maquillage ?\n";
					std::cout << "- D'accord, ma chère.\n";
					std::cout << "- La salle du trone est gardée par un androïde. Il ne te connaît pas encore car il nous a été livré avant-hier, mais il ne devrait\npas te poser de problèmes du moment que tu peux lui prouver ton ";
					std::cout << "identité. Tu n'auras alors qu'à lui dire que tu as ma\npermission et il te laissera passer.\n";
					std::cout << "- J'y vais, ma chère.\n";
					std::cout << "- Reviens vite, Lance !\n";
					std::cout << "Elle vous embrasse une dernière fois avant de se rassoir.\n";
					princesse = true;
				}
				else
				{
					if (std::find(inventaire.begin(), inventaire.end(), "gant") == inventaire.end()) parler_default();
					else
					{
						std::cout << "Roryn se lève :\n";
						std::cout << "- As-tu trouvé mon gant ?\n";
						std::cout << "- Non, ma chère, pas encore.\n";
						std::cout << "- Fait vite, s'il te plaît !\n";
					}
				}
				break;

			case 6:
				std::cout << "Les serviteurs et les cuisiniers sont très occupés. Ce n'est pas le moment de les déranger !\n";
				break;

			default:
				parler_default();
				break;
		}
	}

	else if (niveau == 2)
	{
		switch (num_salle)
		{
			case 0:
				std::cout << "À qui voulez-vous parler ? [Sugar/Brody/Corbin]\n";
				std::getline(std::cin, mdp);
				if (mdp == "Sugar")
				{
					if (decollage_possible) std::cout << "- Vous devriez donner vos ordres au Lieutenant Detmer, Commandant.\n";
					else if (moteur_repare)
					{
						if (remonte_passerelle)
						{
							if (std::find(objets_pris.begin(), objets_pris.end(), "potion") != objets_pris.end() && std::find(inventaire.begin(), inventaire.end(), "potion") == inventaire.end()) std::cout << "- J'ai ma potion, Commandant, mais je sens qu'il nous manque encore des choses...\n";
							else std::cout << "- Commandant, je ne peux pas partir sans ma potion...\n";
						}
						else moteur();
					}
					else
					{
						if (salle_d_eau)
						{
							if (std::find(objets_pris.begin(), objets_pris.end(), "clé4") != objets_pris.end())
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
								std::cout << "- Très bien, voici la clé. Mais rendez-la moi dès que vous en aurez plus besoin.\n";
								std::cout << "Vous recevez la clé '4' !\n";
								objets_pris.push_back("clé4");
								inventaire.push_back("clé4");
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
				}
				else if (mdp == "Brody")
				{
					if (decollage_possible)
					{
						std::cout << "Vous prenez place sur votre siège au centre de la passerelle. Vous attachez votre ceinture de sécurité et un tableau de bord s'allume et se positionne en face de vous.\n";
						std::cout << "- Tout le monde, attachez vos ceintures. Lieutenant Detmer, enclenchez la phase de décollage.\n";
						std::cout << "- Bien reçu, Commandant.\n";
						std::cout << "Vous entendez le moteur classique se mettre en marche. Vous ouvrez une communication radio avec le spatioport.\n";
						std::cout << "- Spacerunner à Tour de contrôle Alpha. Nous demandons l'autorisation de décoller.\n";
						std::cout << "- Ici Tour de contrôle Alpha. Qui est à l'appareil ?\n";
						std::cout << "- Ici le Commandant Lance Meredith du Spacerunner. Numéro d'immatriculation : OPU-TNG-2187.\n";
						std::cout << "- Laissez-moi vérifier... Le numéro est valide, Commandant Meredith. Vous pouvez décollez. Mais pour des raisons de sécurité, vous devez fournir un motif de départ.\n";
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
					else if (moteur_repare)
					{
						if (remonte_passerelle)
						{
							if (std::find(objets_pris.begin(), objets_pris.end(), "carte") != objets_pris.end() && std::find(inventaire.begin(), inventaire.end(), "carte") == inventaire.end()) std::cout << "- Merci pour la carte, Commandant !\n";
							else std::cout << "- Commandant, il faut absolument que vous m'ameniez la carte !\n";
						}
						else moteur();
					}
					else std::cout << "- Commandant, si nous nous dirigeons vers le système Scaroid en vitesse classique, nous mettrons plus de 70 ans pour y arriver...\n";
				}
				else if (mdp == "Corbin")
				{
					if (decollage_possible) std::cout << "- Je ne suis pas un pilote, Commandant.\n";
					else if (moteur_repare)
					{
						if (remonte_passerelle)
						{
							if (std::find(inventaire.begin(), inventaire.end(), "liste") != inventaire.end())
							{
								std::cout << "- Je vous ai déjà donné la liste des ingrédients, Commandant.\n";
								std::cout << "- Oui, Professeur. Mais je ne me souviens plus ce que je dois faire une fois que je les aurais trouvés.\n";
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
								inventaire.push_back("liste");
								objets_pris.push_back("bol");
								inventaire.push_back("bol");
							}
						}
						else moteur();
					}
					else std::cout << "- Je crains que je ne puisse pas vous aider, Commandant. L'ingénieurie n'est pas mon domaine de compétence.\n";
				}
				else
				{
					std::cout << "Il n'y a pas de '" << mdp << "' ici !\n";
					valeur_entree = true;
				}
				break;

			case 1:
				std::cout << "Il n'y a personne dans la cabine d'ascenceur !\n";
				break;

			case 12:
				std::cout << "Cette salle est énorme, mais tristement vide.\n";
				break;

			default:
				parler_default();
				break;
		}
	}

	else if (niveau == 3)
	{
		/*switch (num_salle)
		{

		}*/
		std::cout << "To do.\n";
	}
}