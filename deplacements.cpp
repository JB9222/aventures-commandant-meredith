#include "affichage.h"
#include "global.h"
#include "deplacements.h"

void changer_salle(int num)
{
	num_salle = num;
	afficher_description_salle();
}

//Coder les déplacements
void deplacements(std::string commande)
{
	if (niveau == 1)
	{
		switch (num_salle)
		{
			case 0:
				if (commande == "ouest")
				{
					std::cout << "Vous pénétrez dans le palais du Roi Tresin...\n\n";
					changer_salle(1);
				}
				else std::cout << "Vous aurez le temps d'explorer les jardins après !\n";
				break;

			case 1:
				if (commande == "nord")
				{
					std::cout << "Vous pénétrez dans la galerie des irisations...\n\n";
					changer_salle(2);
				}
				else if (commande == "sud")
				{
					if (!acces_cuisines) std::cout << "La porte est verrouillée.\n";
					else
					{
						std::cout << "Vous pénétrez dans les cuisines...\n\n";
						changer_salle(4);
					}
				}
				else if (commande == "est")
				{
					std::cout << "Vous sortez dans les jardins...\n\n";
					changer_salle(0);
				}
				else
				{
					if (acces_trone)
					{
						std::cout << "Vous pénétrez dans la salle du trône...\n\n";
						changer_salle(6);
					}
					else
					{
						std::cout << "Le garde vous arrête brusquement. Son visage inexpressif et son ton de voix trahissent sa nature d'androïde :\n";
						std::cout << "- Personne n'entre dans la salle du trône sans l'autorisation de sa Majesté ou de son Altesse royale sa fille.\n";
						if (princesse)
						{
							std::cout << "- C'est la princesse qui m'envoie. Elle a oublié son gant.\n";
							std::cout << "- Qui êtes-vous ?\n";
							std::cout << "- Je suis son futur époux.\n";
							std::cout << "- Mon disque dur cérébral ne contient pas de données sur un éventuel fiancé de son Altesse royale !\n";
							std::cout << "Le garde ne vous laissera pas passer tant qu'il n'aura pas de preuves de votre identité. Dommage que vous ayez laissé tous vos\npapiers dans le Spacerunner !\n";
						}
						else std::cout << "Vous vous dites qu'il ne vaut mieux pas insister.\n";
					}
				}
				break;

			case 2:
				if (commande == "nord")
				{
					if (std::find(inventaire.begin(), inventaire.end(), "gant") == inventaire.end())
					{
						std::cout << "Le garde androïde vous dit :\n";
						std::cout << "- Mon disque dur cérébral vous identifie comme étant le Commandant Lance Meredith des Uniformes rouges et le fiancé de son Altesse\nroyale. Vous pouvez circuler.\n";
					}
					std::cout << "Vous pénétrez dans les appartements de la Princesse !\n\n";
					changer_salle(5);
				}
				else if (commande == "sud")
				{
					std::cout << "Vous pénétrez dans la salle de bal...\n\n";
					changer_salle(1);
				}
				else if (commande == "est") std::cout << "Vous voulez traverser la baie vitrée ?!\n";
				else
				{
					std::cout << "Vous pénétrez dans un salon...\n\n";
					changer_salle(3);
				}
				break;

			case 3:
				if (commande == "est")
				{
					std::cout << "Vous pénétrez dans la galerie des irisations...\n\n";
					changer_salle(2);
				}
				else std::cout << "Il n'y a pas de sortie dans cette direction.\n";
				break;

			case 4:
				if (commande == "nord")
				{
					std::cout << "Vous pénétrez dans la salle de bal...\n\n";
					changer_salle(1);
				}
				else std::cout << "Il n'y a pas de sortie dans cette direction. Sauf si vous voulez vous faire repérer...\n";
				break;

			case 5:
				if (commande == "nord") std::cout << "Il n'y a pas de porte dans cette direction, mais des fenêtres qui donnent sur les jardins. La vue est imprenable...\n";
				else if (commande == "sud")
				{
					if (std::find(inventaire.begin(), inventaire.end(), "gant") != inventaire.end() && porte1_ouverte && porte2_ouverte)
					{
						std::cout << "Vous retournez vers la galerie des irisations quand soudain, vous entendez des coups réguliers provenant de l'intérieur du placard.\n";
						std::cout << "Vous vous empressez de l'ouvrir et vous découvrez le garde du corps de Roryn au milieu de tasses de thé brisées. Vous vous empressez de le libérer de la corde et du baillon dont il est prisonnier.\n";
						std::cout << "- Commandant Lance Meredith des Uniformes rouges ! Son Altesse royale a été enlevée !\n";
						std::cout << "- Enlevée ? Mais c'est terrible ! Mes pires craintes se confirment ! Mais comment se fait-il ? Je croyais que vous la surveilliiez !\n";
						std::cout << "- Un homme mysterieux vêtu de noir avec un écusson en forme de dinosaure rouge sur la poitrine s'est présenté devant la porte des\nappartements de son Altesse royale à 21h32. ";
						std::cout << "Je lui ai demandé ce qu'il faisait ici, mais pour toute réponse, il m'a lancé un\nrayon bleu paralysant, pris mon apparence, ligoté, bailloné et enfermé dans cette commode. ";
						std::cout << "J'entendais son Altesse royale crier mais n'ai rien pu faire pour la secourir.\n";
						std::cout << "- Le scélérat ! Où sont-ils ?\n";
						std::cout << "- Je n'en sais rien. Mais je vous en supplie, sauvez-la !\n";
						std::cout << "- C'est bien ce que j'ai l'intention de faire !\n";
						std::cout << "Déterminé, vous sortez du palais en courant. Comme vous n'arrivez pas à repérer le Professeur Callahan et vos deux fidèles officiers dans la foule, vous contactez Sugar avec votre communicateur.\n";
						std::cout << "- Lieutenant Commandeur van Houten, ici le Commandant Meredith. Est-ce que le Lieutenant Detmer et Callahan sont avec vous ?\n";
						std::cout << "- Oui, nous sommes encore au buffet... Ces petits fours et ces pommes caramélisées sont un régal !... Que ce passe-t-il, Commandant ? Vous semblez très inquiet...\n";
						std::cout << "- Est-ce que vous n'auriez pas hasard pas croisé la Princesse Roryn et son garde du corps ?\n";
						std::cout << "- Je les ai brièvement aperçus de loin. Ils se dirigeaient vers le fond des jardins, mais Roryn n'avait pas l'air d'aller bien.\n";
						std::cout << "- Lieutenant, rendez-vous immédiatement au spatioport avec Monsieur Detmer et Monsieur Callahan. Je vous retrouverai là-bas. Surtout,\nsoyez discrets.\n";
						std::cout << "- À vos ordres, Commandant. Mais puis-je savoir pourquoi ?\n";
						std::cout << "- Roryn a été enlevée ! Nous devons la célivrer avant que tout le monde ne soit au courant !\n";

						niveau = 2;
						num_salle = 0;
						afficher_intro_niveau2();
						afficher_description_salle();
						changement_niveau = true;
						niveau1_fini = true;
					}
					else
					{
						std::cout << "Vous pénétrez dans la galerie des irisations...\n\n";
						changer_salle(2);
					}
				}
				else if (commande == "est")
				{
					if (std::find(inventaire.begin(), inventaire.end(), "gant") != inventaire.end())
					{
						if (porte2_ouverte) std::cout << "Vous avez déjà cherché dans la chambre !\n";
						else
						{
							std::cout << "La Princesse et son garde du corps ne sont pas dans la chambre.\n";
							porte2_ouverte = true;
							if (porte1_ouverte) std::cout << "Ils sont peut-être sortis prendre l'air.\n";
						}
					}
					else std::cout << "Il est très impoli d'entrer dans la chambre de la Princesse sans son accord !\n";
				}
				else
				{
					if (std::find(inventaire.begin(), inventaire.end(), "gant") != inventaire.end())
					{
						if (porte1_ouverte) std::cout << "Vous avez déjà cherché dans la salle de bain !\n";
						else
						{
							std::cout << "La Princesse et son garde du corps ne sont pas dans la salle de bain.\n";
							porte1_ouverte = true;
							if (porte2_ouverte) std::cout << "Ils sont peut-être sortis prendre l'air.\n";
						}
					}
					else std::cout << "Vous n'avez pas besoin d'utiliser la salle de bain pour le moment.\n";
				}
				break;

			case 6:
				if (commande == "nord" || commande == "ouest") std::cout << "Il n'y a pas de porte dans cette direction.\n";
				else if (commande == "sud") std::cout << "Les cuisiniers n'aimeraient pas que vous entriez dans les cuisines. Vous risqueriez de les gêner...\n";
				else
				{
					std::cout << "Vous pénétrez dans la salle de bal...\n\n";
					changer_salle(1);
				}
				break;
		}
	}
	else if (niveau == 2)
	{
		switch (num_salle)
		{
			case 0:
				if (commande == "sud")
				{
					if (changement_niveau)
					{
						std::cout << "";
						changement_niveau = false;
					}
					else
					{
						std::cout << "Vous pénétrez dans l'ascenseur...\n\n";
						changer_salle(1);
					}
				}
				else std::cout << "Il n'y a pas de porte dans cette direction. Pour sortir, prenez l'ascenseur au sud.\n";
				break;

			case 1:
				if (commande == "nord")
				{
					switch (num_etage_spacerunner)
					{
						case -1:
							if (acces_moteur)
							{
								std::cout << "Vous êtes à l'étage -1. Vous entrez dans la salle des machines.\n";
								changer_salle(23);
							}
							else
							{
								std::cout << "VEUILLEZ DIRE LE MOT DE PASSE...\n";
								std::getline(std::cin, mdp);
								if (mdp == "alphabetatango")
								{
									std::cout << "MOT DE PASSE CORRECT. ACCÈS AUTORISÉ.\n\n";
									acces_moteur = true;
								}
								else std::cout << "MOT DE PASSE INCORRECT. ACCÈS REFUSÉ.\n";
								valeur_entree = true;
							}
							break;

						case 0:
							std::cout << "Vous êtes à l'étage 0. Vous sortez dans un couloir...\n";
							changer_salle(18);
							break;

						case 1:
							std::cout << "Vous êtes à l'étage 1. Vous sortez dans un couloir...\n";
							changer_salle(14);
							break;

						case 2:
							std::cout << "Vous êtes à l'étage 2. Vous sortez dans un couloir...\n";
							changer_salle(11);
							break;

						case 3:
							std::cout << "Vous êtes à l'étage 3. Vous sortez dans un couloir...\n";
							changer_salle(2);
							break;

						case 4:
							std::cout << "Vous êtes à l'étage 4. Vous entrez dans la passerelle...\n";
							changer_salle(0);
							break;
					}
				}
				else std::cout << "La sortie est au nord.\n";
				break;

			case 2:
				if (commande == "nord") std::cout << "Il n'y a pas de porte dans cette direction.\n";
				else if (commande == "sud")
				{
					std::cout << "Vous pénétrez dans l'ascenseur...\n\n";
					changer_salle(1);
				}
				else if (commande == "ouest")
				{
					if (!acces_salle3) std::cout << "La porte est verrouillée.\n";
					else
					{
						std::cout << "Vous prenez la porte ouest...\n";
						changer_salle(3);
					}
				}
				else
				{
					std::cout << "Vous prenez la porte est...\n";
					changer_salle(7);
				}
				break;

			case 3:
				if (commande == "nord")
				{
					if (acces_salle4)
					{
						std::cout << "Vous pénétrez dans une chambre...\n";
						changer_salle(4);
					}
					else std::cout << "La porte est verrouillée.\n";
				}
				else if (commande == "sud")
				{
					std::cout << "Vous pénétrez dans une chambre...\n";
					changer_salle(6);
				}
				else if (commande == "ouest")
				{
					std::cout << "Vous pénétrez dans une chambre...\n";
					changer_salle(5);
				}
				else
				{
					std::cout << "Vous sortez de la pièce...\n";
					changer_salle(2);
				}
				break;

			case 4:
				if (commande == "sud")
				{
					std::cout << "Vous quittez la pièce...\n";
					changer_salle(3);
				}
				else std::cout << "Vous ne pouvez pas sortir par là !\n";
				break;

			case 5:
				if (commande == "est")
				{
					std::cout << "Vous quittez la pièce...\n";
					changer_salle(3);
				}
				else std::cout << "Vous ne pouvez pas sortir par là !\n";
				break;

			case 6:
				if (commande == "nord")
				{
					std::cout << "Vous quittez la pièce...\n";
					changer_salle(3);
				}
				else std::cout << "Vous ne pouvez pas sortir par là !\n";
				break;

			case 7:
				if (commande == "nord")
				{
					std::cout << "Vous pénétrez dans une chambre...\n";
					changer_salle(8);
				}
				else if (commande == "sud")
				{
					std::cout << "Vous pénétrez dans une chambre...\n";
					changer_salle(9);
				}
				else if (commande == "est")
				{
					std::cout << "Vous pénétrez dans une chambre...\n";
					changer_salle(10);
				}
				else
				{
					std::cout << "Vous sortez de la pièce...\n";
					changer_salle(2);
				}
				break;

			case 8:
				if (commande == "sud")
				{
					std::cout << "Vous quittez la pièce...\n";
					changer_salle(7);
				}
				else std::cout << "Vous ne pouvez pas sortir par là !\n";
				break;

			case 9:
				if (commande == "nord")
				{
					std::cout << "Vous quittez la pièce...\n";
					changer_salle(7);
				}
				else std::cout << "Vous ne pouvez pas sortir par là !\n";
				break;

			case 10:
				if (commande == "ouest")
				{
					std::cout << "Vous quittez la pièce...\n";
					changer_salle(7);
				}
				else std::cout << "Vous ne pouvez pas sortir par là !\n";
				break;

			case 11:
				if (commande == "nord") std::cout << "Il n'y a pas de porte dans cette direction.\n";
				else if (commande == "sud")
				{
					std::cout << "Vous pénétrez dans l'ascenseur...\n\n";
					changer_salle(1);
				}
				else if (commande == "ouest")
				{
					std::cout << "Vous prenez la porte ouest...\n";
					changer_salle(12);
				}
				else
				{
					std::cout << "Vous prenez la porte est...\n";
					changer_salle(13);
					if (!salle_d_eau) salle_d_eau = true;
				}
				break;

			case 12:
				if (commande == "est")
				{
					std::cout << "Vous sortez des dortoirs...\n";
					changer_salle(11);
				}
				else std::cout << "La sortie n'est pas dans cette direction !\n";
				break;

			case 13:
				if (commande == "ouest")
				{
					std::cout << "Vous sortez de la salle d'eau...\n";
					changer_salle(11);
				}
				else std::cout << "La sortie n'est pas dans cette direction !\n";
				break;

			case 14:
				if (commande == "nord") std::cout << "Il n'y a pas de porte dans cette direction...\n";
				else if (commande == "sud")
				{
					std::cout << "Vous pénétrez dans l'ascenseur...\n\n";
					changer_salle(1);
				}
				else if (commande == "ouest")
				{
					std::cout << "Vous prenez la porte ouest...\n";
					changer_salle(15);
				}
				else
				{
					std::cout << "Vous prenez la porte est...\n";
					changer_salle(17);
				}
				break;

			case 15:
				if (commande == "ouest")
				{
					if (acces_cuisines2)
					{
						std::cout << "Vous prenez la porte ouest...\n";
						changer_salle(16);
					}
					else std::cout << "La porte est bloquée et impossible à ouvrir.\n";
				}
				else if (commande == "est")
				{
					std::cout << "Vous prenez la porte est...";
					changer_salle(14);
				}
				else std::cout << "Il n'y a pas de porte dans cette direction.\n";
				break;

			case 16:
				if (commande == "est")
				{
					std::cout << "Vous sortez des cuisines...\n";
					changer_salle(15);
				}
				else std::cout << "La sortie n'est pas dans cette direction !\n";
				break;

			case 17:
				if (commande == "ouest")
				{
					std::cout << "Vous sortez de la salle polyvalente...\n";
					changer_salle(14);
				}
				else std::cout << "La sortie n'est pas dans cette direction !\n";
				break;

			case 18:
				if (commande == "nord") std::cout << "Ce n'est clairement pas le moment de sortir du Spacerunner ! Vous avez une Princesse à sauver !\n";
				else if (commande == "sud")
				{
					std::cout << "Vous pénétrez dans l'ascenseur...\n\n";
					changer_salle(1);
				}
				else if (commande == "ouest")
				{
					if (acces_salle19)
					{
						std::cout << "Vous prenez la porte ouest...\n";
						changer_salle(19);
					}
					else std::cout << "La porte est verrouillée.\n";
				}
				else
				{
					std::cout << "Vous prenez la porte est...\n";
					changer_salle(21);
				}
				break;

			case 19:
				if (commande == "nord")
				{
					std::cout << "Vous pénétrez dans les dortoirs...\n";
					changer_salle(20);
				}
				else if (commande == "est")
				{
					std::cout << "Vous sortez de l'infirmerie...\n";
					changer_salle(18);
				}
				else std::cout << "Il n'y a pas de porte dans cette direction.\n";
				break;

			case 20:
				if (commande == "sud")
				{
					std::cout << "Vous retournez dans l'infirmerie...\n";
					changer_salle(19);
				}
				else std::cout << "Il n'y a pas de porte dans cette direction.\n";
				break;

			case 21:
				if (commande == "nord")
				{
					std::cout << "Vous pénétrez dans une pièce annexe...\n";
					changer_salle(22);
				}
				else if (commande == "ouest")
				{
					std::cout << "Vous retournez dans le couloir...\n";
					changer_salle(18);
				}
				else std::cout << "Il n'y a pas de porte dans cette direction.\n";
				break;

			case 22:
				if (commande == "sud")
				{
					std::cout << "Vous retournez dans la salle principale...\n";
					changer_salle(21);
				}
				else std::cout << "Il n'y a pas de porte dans cette direction.\n";
				break;

			case 23:
				if (commande == "sud")
				{
					std::cout << "Vous pénétrez dans l'ascenseur...\n\n";
					changer_salle(1);
				}
				else std::cout << "Il n'y a pas de porte dans cette direction. Pour sortir, prenez l'ascenseur au sud.\n";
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