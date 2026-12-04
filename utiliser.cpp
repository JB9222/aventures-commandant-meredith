#include "affichage.h"
#include "global.h"
#include "utiliser.h"

// Utilisation des objets de l'inventaire

void arme()
{
    std::cout << "Vous vous dites que vous feriez mieux de vous procurer une arme avant de décoller afin de pouvoir affronter le ravisseur de Roryn.\n";
}

void micro_ondes()
{
    std::cout << "Vous fermez le four à micro-ondes et démarrez la cuisson. Dès que vous entendez le 'bip' caractéristique, vous ouvrez le four et récupérez son contenu. C'est de la potion de Mère-Nature !\n";
    std::cout << "Vous prenez le bol de potion et le rangez dans votre inventaire.\n";
}

void utiliser_default()
{
    std::cout << "Vous ne pouvez pas utiliser cet objet ici.\n";
}

// Detmer a-t-il reçu la carte et van Houten sa potion ?
bool carte_et_potion_donnees()
{
    return deja_utilise("carte") && deja_utilise("potion");
}

// Appelé après avoir donné la carte ou la potion sur la passerelle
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

static bool est_ingredient(const std::string& nom)
{
    return nom == "poudre" || nom == "feuilles" || nom == "eau" || nom == "poulpe";
}

void utiliser(const std::string& nom)
{
    if (nom.empty())
    {
        std::cout << "Je ne sais pas quel objet je dois utiliser...\n";
        return;
    }

    auto position = std::find(inventaire.begin(), inventaire.end(), nom);
    if (position == inventaire.end())
    {
        std::cout << "Il n'y a pas de '" << nom << "' dans l'inventaire.\n";
        return;
    }

    if (nom == "chocolat")
    {
        std::cout << "Vous mangez le chocolat. C'est très bon, mais vous vous dites que cela ne va pas vous servir à grand chose...\n";
        inventaire.erase(position);
    }
    else if (nom == "clé" && niveau == 1 && num_salle == 1)
    {
        std::cout << "Vous déverrouillez la porte sud.\n";
        inventaire.erase(position);
        acces_cuisines = true;
    }
    else if (nom == "journal" && niveau == 1 && num_salle == 1)
    {
        std::cout << "Vous montrez le journal au garde :\n";
        std::cout << "- Vous êtes donc le fiancé de son Altesse royale ? Et vous vous appelez le Commandant Lance Meredith des Uniformes rouges ?\n";
        std::cout << "- Oui, c'est exact. Puis-je accéder à la salle du trône ?\n";
        std::cout << "- Laissez-moi le temps d'enregistrer votre identité dans mon disque dur cérébral... Cette opération risque de prendre du temps...\nVoilà, c'est fait.\n";
        std::cout << "Avez-vous l'autorisation de sa Majesté ou de son Altesse royale pour pénétrer dans la salle du trône ? \n";
        if (!princesse)
        {
            std::cout << "- Non, je ne l'ai pas...\n";
            std::cout << "- Je ne peux pas vous laisser passer.\n";
        }
        else
        {
            std::cout << "- Oui. Elle a oublié son gant et souhaite que je le récupère.\n";
            std::cout << "- Très bien, Commandant Lance Meredith des Uniformes rouges. Vous pouvez circuler.\n";
            std::cout << "Vous pouvez désormais entrer dans la salle du trône !\n";
            inventaire.erase(position);
            acces_trone = true;
        }
    }
    else if (nom == "clé1" && niveau == 2 && num_salle == 18)
    {
        std::cout << "Vous insérez la clé magnétique dans une fente située à côté de la porte.\n";
        inventaire.erase(position);
        acces_salle19 = true;
    }
    else if (nom == "clé2" && niveau == 2 && num_salle == 2)
    {
        std::cout << "Vous insérez la clé magnétique dans une fente située à côté de la porte.\n";
        inventaire.erase(position);
        acces_salle3 = true;
    }
    else if (nom == "clé3" && niveau == 2 && num_salle == 3)
    {
        std::cout << "Vous insérez la clé magnétique dans une fente située à côté de la porte nord.\n";
        inventaire.erase(position);
        acces_salle4 = true;
    }
    else if (nom == "clé4" && niveau == 2 && num_salle == 13)
    {
        std::cout << "Vous insérez la clé magnétique dans une fente située près de la porte de la salle d'eau des femmes.\n";
        inventaire.erase(position);
        acces_femmes = true;
    }
    else if (nom == "tube" && niveau == 2 && num_salle == 23)
    {
        if (deja_pris("couvercle"))
        {
            std::cout << "Vous retirez délicatement le tube abîmé du compartiment et insérez le tube neuf jusqu'à ce que vous entendiez un 'clic'.\n";
            std::cout << "Vous jetez le tube abîmé dans une caisse prévue à cet effet.\n";
            std::cout << "Il faut maintenant nettoyer le compartiment pour enlever toutes les poussières susceptibles d'endommager les autres tubes.\n";
            inventaire.erase(position);
            tube_change = true;
        }
        else std::cout << "Le compartiment est fermé !\n";
    }
    else if (nom == "bol" && niveau == 2 && num_salle == 17)
    {
        std::cout << "Vous ouvrez le four à micro-ondes et déposez le bol à l'intérieur.\n";
        inventaire.erase(position);
    }
    else if (est_ingredient(nom) && niveau == 2 && num_salle == 17 && deja_utilise("bol"))
    {
        if (nom == "poudre") std::cout << "Vous versez la poudre dans le bol.\n";
        else if (nom == "feuilles") std::cout << "Vous déposez les feuilles dans le bol.\n";
        else if (nom == "eau") std::cout << "Vous versez l'eau dans le bol.\n";
        else std::cout << "Vous déposez le poulpe dans le bol.\n";
        inventaire.erase(position);
        verifier_potion();
    }
    else if (nom == "note1") std::cout << "'alphabetatango'\n";
    else if (nom == "note2") std::cout << "'noiamyourfather'\n";
    else if (nom == "carte" && moteur_repare && niveau == 2 && num_salle == 0)
    {
        std::cout << "Vous donnez la carte au Lieutenant Brody Detmer.\n";
        std::cout << "- Merci, Commandant ! Nous pouvons partir.\n";
        inventaire.erase(position);
        verifier_decollage();
    }
    else if (nom == "serviette" && niveau == 2 && num_salle == 23 && tube_change)
    {
        std::cout << "Vous nettoyez le compartiment avec la serviette. Une fois que vous avez terminé, vous jetez la serviette dans une poubelle.\n";
        std::cout << "Tout est propre ! Il ne vous reste plus qu'à fermer le compartiment.\n";
        inventaire.erase(position);
        compartiment_nettoye = true;
    }
    else if (nom == "liste") std::cout << "'Au milieu de la Mer, vivait un Kraken près d'une île Arboricole, avec du sable pareil à du Sucre...'\n";
    else if (nom == "pied-de-biche")
    {
        if (niveau == 2 && num_salle == 15)
        {
            if (acces_cuisines2) std::cout << "La porte est déjà ouverte !\n";
            else
            {
                std::cout << "Vous forcez l'ouverture de la porte de fer avec le pied-de-biche.\n";
                std::cout << "Les cuisines du Spacerunner sont maintenant accessibles !\n";
                std::cout << "Vous remettez le pied-de-biche dans votre inventaire.\n";
                acces_cuisines2 = true;
            }
        }
        else if (niveau == 2 && num_salle == 23)
        {
            if (acces_cuisines2)
            {
                std::cout << "Vous utilisez le pied-de-biche sur le couvercle.\n";
                std::cout << "Vous réussissez à débloquer le couvercle, mais le pied-de-biche se casse et est désormais inutilisable.\n";
                inventaire.erase(position);
                couvercle_debloque = true;
            }
            else std::cout << "Vous avez l'intuition qu'il faut utiliser cet objet autre part avant de réparer le moteur...\n";
        }
        else utiliser_default();
    }
    else if (nom == "pain" && niveau == 2 && num_salle == 22)
    {
        std::cout << "Vous saisissez votre morceau de pain et le lancez à l'autre bout de la pièce.\n";
        std::cout << "- Hé, Félicie ! Attrape !\n";
        std::cout << "Le chat bondit en miaulant, attrape le quignon et se sauve.\n";
        inventaire.erase(position);
        chat_parti = true;
    }
    else if (nom == "dossiers")
    {
        std::cout << "Quel dossier voulez-vous consulter ? [1/2/3/4/5/6]\n";
        std::cout << "1. Commandant Lance Meredith\n";
        std::cout << "2. Lieutenant Commandeur Sugar van Houten\n";
        std::cout << "3. Lieutenant Benjamin Wong\n";
        std::cout << "4. Lieutenant Brody Detmer\n";
        std::cout << "5. Lieutenant Amelia D. Brett\n";
        std::cout << "6. Lieutenant Edgar Lawrence\n";
        std::string dossier;
        std::getline(std::cin, dossier);
        afficher_dossier(dossier);
    }
    else if (nom == "potion" && niveau == 2 && num_salle == 0)
    {
        std::cout << "Vous donnez le bol de potion à votre Officier en Second.\n";
        std::cout << "- Merci, Commandant ! Me voilà rassurée !\n";
        inventaire.erase(position);
        verifier_decollage();
    }
    else if (nom == "pistolet")
    {
        // À compléter au niveau 3
        std::cout << "Vous ne pouvez pas utiliser cet objet ici. C'est trop dangereux.\n";
    }
    else if (nom == "couvercle" && niveau == 2 && num_salle == 23)
    {
        if (compartiment_nettoye)
        {
            std::cout << "Vous remettez le couvercle en place.\n";
            std::cout << "Au bout de quelques minutes, vous entendez un vrombissement provenant du moteur.\n";
            std::cout << "Vous entendez la voix de Sugar van Houten à travers votre communicateur.\n";
            std::cout << "- Commandant, mon tableau de bord indique que le moteur supralumique fonctionne. Vous confirmez ?\n";
            std::cout << "- Oui, je vais annoncer la bonne nouvelle à tout le monde sur la passerelle.\n";
            std::cout << "- Très bien, Commandant. On vous attend.\n";
            inventaire.erase(position);
            moteur_repare = true;
        }
        else std::cout << "Ne brûlez pas les étapes !\n";
    }
    else utiliser_default(); // y compris le gant, qui ne sert à rien pour l'instant
}
