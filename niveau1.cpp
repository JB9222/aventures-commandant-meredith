#include "affichage.h"
#include "commandes.h"
#include "global.h"
#include "niveau1.h"
#include "niveau2.h"

// Niveau 1 : le palais du Roi Tresin.
// Chaque salle regroupe sa description, ses sorties, et ce qu'on peut y prendre, y dire et y utiliser.

namespace niveau1
{

// ============================================================
// L'état du niveau 1
// ============================================================

static bool acces_salle_du_trone = false;   // Le garde de la salle de bal laisse-t-il passer le joueur ?
static bool acces_cuisines = false;         // La porte sud de la salle de bal a-t-elle été déverrouillée ?
static bool gant_demande = false;           // Roryn a-t-elle demandé au joueur d'aller chercher son gant ?
static bool salle_de_bain_fouillee = false; // Le joueur a-t-il cherché Roryn dans sa salle de bain ?
static bool chambre_fouillee = false;       // Le joueur a-t-il cherché Roryn dans sa chambre ?

// ============================================================
// Les jardins du palais (point de départ)
// ============================================================

static void jardins_decrire()
{
	std::cout << "Vous êtes dans les jardins du palais.\n";
	std::cout << "Le brouhaha des convives se mêle aux airs de valses joués par un orchestre symphonique.\n";
	std::cout << "À l'ouest se trouve un accès qui mène vers la salle de bal.\n";
	std::cout << "Un homme vous fait signe.\n";
}

static void jardins_aller(const std::string& direction)
{
	if (direction == "ouest")
	{
		std::cout << "Vous pénétrez dans le palais du Roi Tresin...\n\n";
		changer_salle(SALLE_DE_BAL);
	}
	else std::cout << "Vous aurez le temps d'explorer les jardins après !\n";
}

static void jardins_parler()
{
	std::cout << "L'homme qui vous faisait signe va à votre rencontre. Vous reconnaissez immédiatement un de vos amis de l'Académie des Uniformes\nrouges, James Rushford.\n";
	std::cout << "- Salut Lance ! Comment ça va depuis le temps ?\n";
	std::cout << "- Salut James ! Je vais très bien merci. Je suis étonné de te voir ici ! Toi aussi tu es en permission ?\n";
	std::cout << "- Oui. Je suis venu avec ma compagne pour voir le feu d'artifice. Il paraît qu'il sera grandiose cette année.\n";
	std::cout << "- J'espère bien ! Est-ce que tu n'aurais pas vu Roryn, par hasard ?\n";
	std::cout << "- Non, elle n'est pas encore arrivée. Elle est peut-être dans ses appartements. Félicitations pour vos fiançailles, au passage.\n";
	std::cout << "- Merci, James. Je vais la chercher. À tout à l'heure !\n";
	std::cout << "- À tout à l'heure, Lance !\n";
}

static const Salle jardins = {
	.decrire = jardins_decrire,
	.aller = jardins_aller,
	.parler = jardins_parler,
};

// ============================================================
// La salle de bal
// ============================================================

static void salle_de_bal_decrire()
{
	std::cout << "Vous êtes dans la salle de bal.\n";
	std::cout << "Les convives épuisés par le bruit dans les jardins se sont refugiés dans cette pièce pour danser tranquillement.\n";
	std::cout << "Des portes se trouvent dans toutes les directions et communiquent avec le reste du palais.\n";
	if (acces_salle_du_trone) std::cout << "Le garde s'est écarté de la porte ouest pour vous laisser passer.\n";
	else std::cout << "Un soldat garde stoïquement la porte ouest.\n";
}

static void salle_de_bal_aller(const std::string& direction)
{
	if (direction == "nord")
	{
		std::cout << "Vous pénétrez dans la galerie des irisations...\n\n";
		changer_salle(GALERIE);
	}
	else if (direction == "sud")
	{
		if (!acces_cuisines) std::cout << "La porte est verrouillée.\n";
		else
		{
			std::cout << "Vous pénétrez dans les cuisines...\n\n";
			changer_salle(CUISINES);
		}
	}
	else if (direction == "est")
	{
		std::cout << "Vous sortez dans les jardins...\n\n";
		changer_salle(JARDINS);
	}
	else if (acces_salle_du_trone)
	{
		std::cout << "Vous pénétrez dans la salle du trône...\n\n";
		changer_salle(SALLE_DU_TRONE);
	}
	else
	{
		std::cout << "Le garde vous arrête brusquement. Son visage inexpressif et son ton de voix trahissent sa nature d'androïde :\n";
		std::cout << "- Personne n'entre dans la salle du trône sans l'autorisation de sa Majesté ou de son Altesse royale sa fille.\n";
		if (gant_demande)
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

static void salle_de_bal_parler()
{
	std::cout << "Les danseurs vous font comprendre qu'ils n'aimeraient pas être dérangés.\n";
}

static bool salle_de_bal_utiliser(const std::string& objet)
{
	if (objet == "clé")
	{
		std::cout << "Vous déverrouillez la porte sud.\n";
		retirer(objet);
		acces_cuisines = true;
	}
	else if (objet == "journal")
	{
		std::cout << "Vous montrez le journal au garde :\n";
		std::cout << "- Vous êtes donc le fiancé de son Altesse royale ? Et vous vous appelez le Commandant Lance Meredith des Uniformes rouges ?\n";
		std::cout << "- Oui, c'est exact. Puis-je accéder à la salle du trône ?\n";
		std::cout << "- Laissez-moi le temps d'enregistrer votre identité dans mon disque dur cérébral... Cette opération risque de prendre du temps...\nVoilà, c'est fait.\n";
		std::cout << "Avez-vous l'autorisation de sa Majesté ou de son Altesse royale pour pénétrer dans la salle du trône ? \n";
		if (!gant_demande)
		{
			std::cout << "- Non, je ne l'ai pas...\n";
			std::cout << "- Je ne peux pas vous laisser passer.\n";
		}
		else
		{
			std::cout << "- Oui. Elle a oublié son gant et souhaite que je le récupère.\n";
			std::cout << "- Très bien, Commandant Lance Meredith des Uniformes rouges. Vous pouvez circuler.\n";
			std::cout << "Vous pouvez désormais entrer dans la salle du trône !\n";
			retirer(objet);
			acces_salle_du_trone = true;
		}
	}
	else return false;
	return true;
}

static const Salle salle_de_bal = {
	.decrire = salle_de_bal_decrire,
	.aller = salle_de_bal_aller,
	.parler = salle_de_bal_parler,
	.utiliser = salle_de_bal_utiliser,
};

// ============================================================
// La galerie des irisations
// ============================================================

static void galerie_decrire()
{
	std::cout << "Vous êtes dans la galerie des irisations, inondée par la clarté lunaire et les lampes extérieures.\n";
	std::cout << "La longue baie vitrée multicolore à l'est donne une vue splendide sur les jardins. Vous vous remémorez les longues balades au\nclair des lunes que vous avez faites en compagnie de Roryn.\n";
	std::cout << "À l'ouest se trouve une porte et un escalier menant aux étages supérieurs.\n";
	std::cout << "Vous savez qu'il est inutile d'emprunter les escaliers car les appartements de votre fiancée se trouvent au rez-de-chaussée.\n";
	std::cout << "Au nord se trouve une grande porte richement décorée, ";
	if (!possede("gant")) std::cout << "devant laquelle se tient un garde physiquement semblable à celui qui se trouve dans la salle de bal.\n";
	else std::cout << "mais le garde du corps de Roryn est absent.\n";
}

static void galerie_aller(const std::string& direction)
{
	if (direction == "nord")
	{
		if (!possede("gant"))
		{
			std::cout << "Le garde androïde vous dit :\n";
			std::cout << "- Mon disque dur cérébral vous identifie comme étant le Commandant Lance Meredith des Uniformes rouges et le fiancé de son Altesse\nroyale. Vous pouvez circuler.\n";
		}
		std::cout << "Vous pénétrez dans les appartements de la Princesse !\n\n";
		changer_salle(APPARTEMENTS);
	}
	else if (direction == "sud")
	{
		std::cout << "Vous pénétrez dans la salle de bal...\n\n";
		changer_salle(SALLE_DE_BAL);
	}
	else if (direction == "est") std::cout << "Vous voulez traverser la baie vitrée ?!\n";
	else
	{
		std::cout << "Vous pénétrez dans un salon...\n\n";
		changer_salle(SALON);
	}
}

static const Salle galerie = {
	.decrire = galerie_decrire,
	.aller = galerie_aller,
};

// ============================================================
// Le salon (on y trouve la clé des cuisines)
// ============================================================

static void salon_decrire()
{
	std::cout << "Vous êtes dans un salon.\n";
	std::cout << "La pièce est petite et sans fenêtres, mais très confortable. Elle est éclairée par une jolie lampe suspendue.\n";
	std::cout << "Des canapés moelleux sont disposés autour d'un téléviseur qui diffuse en continu les actualités de la Voie Lactée.\n";
	std::cout << "Un homme est endormi sur un des canapés. En regardant ses vêtements, vous déterminez qu'il s'agit d'un jeune commis de cuisine.\n";
	if (!deja_pris("clé")) std::cout << "Vous croyez voir une étrange lueur sous le canapé où dort le commis...\n";
	std::cout << "La seule sortie est une porte à l'est qui mène vers la galerie des irisations.\n";
}

static void salon_aller(const std::string& direction)
{
	if (direction == "est")
	{
		std::cout << "Vous pénétrez dans la galerie des irisations...\n\n";
		changer_salle(GALERIE);
	}
	else std::cout << "Il n'y a pas de sortie dans cette direction.\n";
}

static void salon_prendre()
{
	if (deja_pris("clé")) prendre_default();
	else
	{
		std::cout << "Vous vous baissez et prenez la clé qui se trouve sous le canapé.\n";
		ramasser("clé");
	}
}

static void salon_parler()
{
	std::cout << "Vous essayez de réveiller le commis de cuisine, en vain.\n";
	std::cout << "Il semble être plongé dans un profond sommeil.\n";
	std::cout << "C'est alors qu'un reportage télévisé attire votre attention :\n";
	std::cout << "- Le mystère reste entier une semaine après la disparition de la Princesse Mae d'Alioth IV.\n";
	std::cout << "Cette triste nouvelle ravive vos craintes concernant Roryn...\n";
}

static const Salle salon = {
	.decrire = salon_decrire,
	.aller = salon_aller,
	.prendre = salon_prendre,
	.parler = salon_parler,
};

// ============================================================
// Les cuisines (on y trouve le journal)
// ============================================================

static void cuisines_decrire()
{
	std::cout << "Vous êtes dans les cuisines.\n";
	std::cout << "Il semblerait que vous soyez entré dans les cuisines via une porte dérobée.\n";
	std::cout << "Vous n'avez rien à faire là, alors vous essayez de rester discret.\n";
	std::cout << "Il y a deux portes. La porte principale mène vers la salle du trône, mais vous vous ferez repérer si vous passez par là.\n";
	std::cout << "En effet, vous voyez au loin beaucoup de cuisiniers et de serviteurs chargés de victuailles et de vaisselle d'argent emprunter cette porte.\n";
	std::cout << "Pour quitter cette pièce, vous n'aurez pas d'autre choix que de sortir par la porte d'où vous êtes venu.\n";
	std::cout << "À l'ouest se trouvent des caisses pleines de provisions, mais vous n'avez pas faim. À l'est se trouve une pile de journaux.\n";
}

static void cuisines_aller(const std::string& direction)
{
	if (direction == "nord")
	{
		std::cout << "Vous pénétrez dans la salle de bal...\n\n";
		changer_salle(SALLE_DE_BAL);
	}
	else std::cout << "Il n'y a pas de sortie dans cette direction. Sauf si vous voulez vous faire repérer...\n";
}

static void cuisines_prendre()
{
	if (deja_pris("journal")) prendre_default();
	else
	{
		std::cout << "Vous prenez le premier journal qui se trouve sur la pile.\n";
		ramasser("journal");
	}
}

static void cuisines_parler()
{
	std::cout << "Il n'y a personne à qui parler. Sauf si vous voulez vous faire repérer...\n";
}

static const Salle cuisines = {
	.decrire = cuisines_decrire,
	.aller = cuisines_aller,
	.prendre = cuisines_prendre,
	.parler = cuisines_parler,
};

// ============================================================
// Les appartements de la Princesse Roryn (fin du niveau 1)
// ============================================================

static void appartements_decrire()
{
	std::cout << "Vous êtes dans les appartements de la Princesse Roryn d'Iota Mira, héritière de la Couronne.\n";
	std::cout << "Vous reconnaissez immédiatement son petit salon personnel où elle accueille ses proches et ses invités.\n";
	std::cout << "Une table basse ronde est entourée de sièges à accoudoirs très confortables. Il y a également un placard où elle range son service à thé.\n";
	std::cout << "À l'ouest se trouve la porte de sa salle de bain. À l'est se trouve la porte de sa chambre.\n";
	if (!possede("gant"))
	{
		std::cout << "Roryn est assise à côté de sa table basse. Elle est vêtue d'une robe de bal bouffante bleue nuit sertie de lapis-lazulis,\nd'aigue-marines et améthystes et porte un collier ras-du-cou de diamants blancs.\nUn long gant de la même couleur que la robe recouvre son avant-bras gauche.\n";
		std::cout << "Elle sourit en vous voyant.\n";
	}
	else
	{
		std::cout << "Roryn et son garde du corps ne sont pas là. Vous vous dites qu'ils ne doivent pas être loin.\n";
		if (salle_de_bain_fouillee && chambre_fouillee) std::cout << "Ils sont peut-être sortis prendre l'air.\n";
		else if (salle_de_bain_fouillee) std::cout << "Ils sont peut-être dans la chambre à coucher.\n";
		else if (chambre_fouillee) std::cout << "Ils sont peut-être dans la salle de bains.\n";
	}
}

// Le joueur a fouillé la chambre et la salle de bain avec le gant : la Princesse a été enlevée
static void fin_du_niveau1()
{
	std::cout << "Vous retournez vers la galerie des irisations quand soudain, vous entendez des coups réguliers provenant de l'intérieur du placard.\n";
	std::cout << "Vous vous empressez de l'ouvrir et vous découvrez le garde du corps de Roryn au milieu de tasses de thé brisées. Vous vous empressez de le libérer de la corde et du bâillon dont il est prisonnier.\n";
	std::cout << "- Commandant Lance Meredith des Uniformes rouges ! Son Altesse royale a été enlevée !\n";
	std::cout << "- Enlevée ? Mais c'est terrible ! Mes pires craintes se confirment ! Mais comment se fait-il ? Je croyais que vous la surveilliez !\n";
	std::cout << "- Un homme mystérieux vêtu de noir avec un écusson en forme de dinosaure rouge sur la poitrine s'est présenté devant la porte des\nappartements de son Altesse royale à 21h32. ";
	std::cout << "Je lui ai demandé ce qu'il faisait ici, mais pour toute réponse, il m'a lancé un\nrayon bleu paralysant, pris mon apparence, ligoté, bâillonné et enfermé dans cette commode. ";
	std::cout << "J'entendais son Altesse royale crier mais n'ai rien pu faire pour la secourir.\n";
	std::cout << "- Le scélérat ! Où sont-ils ?\n";
	std::cout << "- Je n'en sais rien. Mais je vous en supplie, sauvez-la !\n";
	std::cout << "- C'est bien ce que j'ai l'intention de faire !\n";
	std::cout << "Déterminé, vous sortez du palais en courant. Comme vous n'arrivez pas à repérer le Professeur Callahan et vos deux fidèles officiers dans la foule, vous contactez Sugar avec votre communicateur.\n";
	std::cout << "- Lieutenant Commandeur van Houten, ici le Commandant Meredith. Est-ce que le Lieutenant Detmer et Callahan sont avec vous ?\n";
	std::cout << "- Oui, nous sommes encore au buffet... Ces petits fours et ces pommes caramélisées sont un régal !... Que se passe-t-il, Commandant ? Vous semblez très inquiet...\n";
	std::cout << "- Est-ce que vous n'auriez pas, par hasard, croisé la Princesse Roryn et son garde du corps ?\n";
	std::cout << "- Je les ai brièvement aperçus de loin. Ils se dirigeaient vers le fond des jardins, mais Roryn n'avait pas l'air d'aller bien.\n";
	std::cout << "- Lieutenant, rendez-vous immédiatement au spatioport avec Monsieur Detmer et Monsieur Callahan. Je vous retrouverai là-bas. Surtout,\nsoyez discrets.\n";
	std::cout << "- À vos ordres, Commandant. Mais puis-je savoir pourquoi ?\n";
	std::cout << "- Roryn a été enlevée ! Nous devons la délivrer avant que tout le monde ne soit au courant !\n";

	niveau = 2;
	num_salle = niveau2::PASSERELLE;
	afficher_intro_niveau2();
	afficher_description_salle();
}

static void appartements_aller(const std::string& direction)
{
	if (direction == "nord") std::cout << "Il n'y a pas de porte dans cette direction, mais des fenêtres qui donnent sur les jardins. La vue est imprenable...\n";
	else if (direction == "sud")
	{
		if (possede("gant") && salle_de_bain_fouillee && chambre_fouillee) fin_du_niveau1();
		else
		{
			std::cout << "Vous pénétrez dans la galerie des irisations...\n\n";
			changer_salle(GALERIE);
		}
	}
	else if (direction == "est")
	{
		// La chambre de Roryn
		if (possede("gant"))
		{
			if (chambre_fouillee) std::cout << "Vous avez déjà cherché dans la chambre !\n";
			else
			{
				std::cout << "La Princesse et son garde du corps ne sont pas dans la chambre.\n";
				chambre_fouillee = true;
				if (salle_de_bain_fouillee) std::cout << "Ils sont peut-être sortis prendre l'air.\n";
			}
		}
		else std::cout << "Il est très impoli d'entrer dans la chambre de la Princesse sans son accord !\n";
	}
	else
	{
		// La salle de bain de Roryn
		if (possede("gant"))
		{
			if (salle_de_bain_fouillee) std::cout << "Vous avez déjà cherché dans la salle de bain !\n";
			else
			{
				std::cout << "La Princesse et son garde du corps ne sont pas dans la salle de bain.\n";
				salle_de_bain_fouillee = true;
				if (chambre_fouillee) std::cout << "Ils sont peut-être sortis prendre l'air.\n";
			}
		}
		else std::cout << "Vous n'avez pas besoin d'utiliser la salle de bain pour le moment.\n";
	}
}

static void appartements_parler()
{
	if (!gant_demande)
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
		std::cout << "- La salle du trône est gardée par un androïde. Il ne te connaît pas encore car il nous a été livré avant-hier, mais il ne devrait\npas te poser de problèmes du moment que tu peux lui prouver ton ";
		std::cout << "identité. Tu n'auras alors qu'à lui dire que tu as ma\npermission et il te laissera passer.\n";
		std::cout << "- J'y vais, ma chère.\n";
		std::cout << "- Reviens vite, Lance !\n";
		std::cout << "Elle vous embrasse une dernière fois avant de se rassoir.\n";
		gant_demande = true;
	}
	else if (possede("gant")) parler_default(); // Roryn a disparu
	else
	{
		std::cout << "Roryn se lève :\n";
		std::cout << "- As-tu trouvé mon gant ?\n";
		std::cout << "- Non, ma chère, pas encore.\n";
		std::cout << "- Fais vite, s'il te plaît !\n";
	}
}

static const Salle appartements = {
	.decrire = appartements_decrire,
	.aller = appartements_aller,
	.parler = appartements_parler,
};

// ============================================================
// La salle du trône (on y trouve le gant de Roryn)
// ============================================================

static void salle_du_trone_decrire()
{
	std::cout << "Vous êtes dans la salle du trône.\n";
	std::cout << "Le trône du Roi Tresin surplombe cette immense salle. Des serviteurs s'affairent autour d'une immense table de banquet où tout le\nmonde ira dîner après le traditionnel feu d'artifice.\n";
	std::cout << "Vous repérez la place destinée au Roi, ainsi que celle destinée à la Princesse. Vous constatez avec bonheur que la place que l'on\nvous a assignée est en face de la sienne.\n";
	std::cout << "De délicieuses odeurs provenant des différents plats déposés sur la table vous titillent les narines.\n";
	if (!deja_pris("gant")) std::cout << "Un gant se trouve par terre, près du trône.\n";
	std::cout << "Une porte au sud mène vers les cuisines. Une autre porte à l'est mène vers la salle de bal.\n";
}

static void salle_du_trone_aller(const std::string& direction)
{
	if (direction == "nord" || direction == "ouest") std::cout << "Il n'y a pas de porte dans cette direction.\n";
	else if (direction == "sud") std::cout << "Les cuisiniers n'aimeraient pas que vous entriez dans les cuisines. Vous risqueriez de les gêner...\n";
	else
	{
		std::cout << "Vous pénétrez dans la salle de bal...\n\n";
		changer_salle(SALLE_DE_BAL);
	}
}

static void salle_du_trone_prendre()
{
	if (deja_pris("gant")) prendre_default();
	else
	{
		std::cout << "Vous prenez le gant qui est posé près du trône du Roi Tresin.\n";
		ramasser("gant");
	}
}

static void salle_du_trone_parler()
{
	std::cout << "Les serviteurs et les cuisiniers sont très occupés. Ce n'est pas le moment de les déranger !\n";
}

static const Salle salle_du_trone = {
	.decrire = salle_du_trone_decrire,
	.aller = salle_du_trone_aller,
	.prendre = salle_du_trone_prendre,
	.parler = salle_du_trone_parler,
};

// ============================================================

// Dans le même ordre que l'enum NumSalle de niveau1.h
static const Salle* const salles[NOMBRE_DE_SALLES] = {
	&jardins,
	&salle_de_bal,
	&galerie,
	&salon,
	&cuisines,
	&appartements,
	&salle_du_trone,
};

const Salle& salle(int num)
{
	return *salles[num];
}

}
