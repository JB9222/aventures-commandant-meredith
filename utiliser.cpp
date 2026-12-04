#include "affichage.h"
#include "global.h"
#include "utiliser.h"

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

void utiliser(std::string nom)
{
    if (nom.empty()) std::cout << "Je ne sais pas quel objet je dois utiliser...\n";
    else
    {
        std::vector<std::string>::iterator position = std::find(inventaire.begin(), inventaire.end(), nom);

        if (position != inventaire.end())
        {
            if (nom == "chocolat")
            {
                std::cout << "Vous mangez le chocolat. C'est très bon, mais vous vous dites que cela ne va pas vous servir à grand chose...\n";
                inventaire.erase(position);
            }
            else if (nom == "clé" && niveau == 1 && num_salle == 1)
            {
                std::cout << "Vous déverouillez la porte sud.\n";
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
            else if (nom == "gant")
            {
                // To do
                std::cout << "Vous ne pouvez pas utiliser cet objet ici.\n";
            }
            else if (nom == "clé1" && niveau == 2 && num_salle == 18)
            {
                std::cout << "Vous incérez la clé magnétique dans une fente située à côté de la porte.\n";
                inventaire.erase(position);
                acces_salle19 = true;
            }
            else if (nom == "clé2" && niveau == 2 && num_salle == 2)
            {
                std::cout << "Vous incérez la clé magnétique dans une fente située à côté de la porte.\n";
                inventaire.erase(position);
                acces_salle3 = true;
            }
            else if (nom == "clé3" && niveau == 2 && num_salle == 3)
            {
                std::cout << "Vous incérez la clé magnétique dans une fente située à côté de la porte nord.\n";
                inventaire.erase(position);
                acces_salle4 = true;
            }
            else if (nom == "clé4" && niveau == 2 && num_salle == 13)
            {
                std::cout << "Vous incérez la clé magnétique dans une fente située près de la porte de la salle d'eau des femmes.\n";
                inventaire.erase(position);
                acces_femmes = true;
            }
            else if (nom == "tube" && niveau == 2 && num_salle == 23)
            {
                if (std::find(objets_pris.begin(), objets_pris.end(), "couvercle") != objets_pris.end())
                {
                    std::cout << "Vous retirez délicatement le tube abîmé du compartiment et insérez le tube neuf jusqu'à ce que vous entendez un 'clic'.\n";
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
            else if (nom == "poudre" && niveau == 2 && num_salle == 17 && (std::find(objets_pris.begin(), objets_pris.end(), "bol") != objets_pris.end()) && std::find(inventaire.begin(), inventaire.end(), "bol") == inventaire.end())
            {
                std::cout << "Vous versez la poudre dans le bol.\n";
                inventaire.erase(position);

                bool poudre = std::find(inventaire.begin(), inventaire.end(), "poudre") != inventaire.end();
                bool poudre_pris = std::find(objets_pris.begin(), objets_pris.end(), "poudre") != objets_pris.end();
                bool feuilles = std::find(inventaire.begin(), inventaire.end(), "feuilles") != inventaire.end();
                bool feuilles_pris = std::find(objets_pris.begin(), objets_pris.end(), "feuilles") != objets_pris.end();
                bool eau = std::find(inventaire.begin(), inventaire.end(), "eau") != inventaire.end();
                bool eau_pris = std::find(objets_pris.begin(), objets_pris.end(), "eau") != objets_pris.end();
                bool poulpe = std::find(inventaire.begin(), inventaire.end(), "poulpe") != inventaire.end();
                bool poulpe_pris = std::find(objets_pris.begin(), objets_pris.end(), "poulpe") != objets_pris.end();
                if (poudre_pris && !poudre && feuilles_pris && !feuilles && eau_pris && !eau && poulpe_pris && !poulpe)
                {
                    micro_ondes();
                    objets_pris.push_back("potion");
                    inventaire.push_back("potion");
                    if (std::find(objets_pris.begin(), objets_pris.end(), "pistolet") == objets_pris.end()) arme();
                }
            }
            else if (nom == "feuilles" && niveau == 2 && num_salle == 17 && (std::find(objets_pris.begin(), objets_pris.end(), "bol") != objets_pris.end()) && std::find(inventaire.begin(), inventaire.end(), "bol") == inventaire.end())
            {
                std::cout << "Vous déposez les feuilles dans le bol.\n";
                inventaire.erase(position);

                bool poudre = std::find(inventaire.begin(), inventaire.end(), "poudre") != inventaire.end();
                bool poudre_pris = std::find(objets_pris.begin(), objets_pris.end(), "poudre") != objets_pris.end();
                bool feuilles = std::find(inventaire.begin(), inventaire.end(), "feuilles") != inventaire.end();
                bool feuilles_pris = std::find(objets_pris.begin(), objets_pris.end(), "feuilles") != objets_pris.end();
                bool eau = std::find(inventaire.begin(), inventaire.end(), "eau") != inventaire.end();
                bool eau_pris = std::find(objets_pris.begin(), objets_pris.end(), "eau") != objets_pris.end();
                bool poulpe = std::find(inventaire.begin(), inventaire.end(), "poulpe") != inventaire.end();
                bool poulpe_pris = std::find(objets_pris.begin(), objets_pris.end(), "poulpe") != objets_pris.end();
                if (poudre_pris && !poudre && feuilles_pris && !feuilles && eau_pris && !eau && poulpe_pris && !poulpe)
                {
                    micro_ondes();
                    objets_pris.push_back("potion");
                    inventaire.push_back("potion");
                    if (std::find(objets_pris.begin(), objets_pris.end(), "pistolet") == objets_pris.end()) arme();
                }
            }
            else if (nom == "eau" && niveau == 2 && num_salle == 17 && (std::find(objets_pris.begin(), objets_pris.end(), "bol") != objets_pris.end()) && std::find(inventaire.begin(), inventaire.end(), "bol") == inventaire.end())
            {
                std::cout << "Vous versez l'eau dans le bol.\n";
                inventaire.erase(position);

                bool poudre = std::find(inventaire.begin(), inventaire.end(), "poudre") != inventaire.end();
                bool poudre_pris = std::find(objets_pris.begin(), objets_pris.end(), "poudre") != objets_pris.end();
                bool feuilles = std::find(inventaire.begin(), inventaire.end(), "feuilles") != inventaire.end();
                bool feuilles_pris = std::find(objets_pris.begin(), objets_pris.end(), "feuilles") != objets_pris.end();
                bool eau = std::find(inventaire.begin(), inventaire.end(), "eau") != inventaire.end();
                bool eau_pris = std::find(objets_pris.begin(), objets_pris.end(), "eau") != objets_pris.end();
                bool poulpe = std::find(inventaire.begin(), inventaire.end(), "poulpe") != inventaire.end();
                bool poulpe_pris = std::find(objets_pris.begin(), objets_pris.end(), "poulpe") != objets_pris.end();
                if (poudre_pris && !poudre && feuilles_pris && !feuilles && eau_pris && !eau && poulpe_pris && !poulpe)
                {
                    micro_ondes();
                    objets_pris.push_back("potion");
                    inventaire.push_back("potion");
                    if (std::find(objets_pris.begin(), objets_pris.end(), "pistolet") == objets_pris.end()) arme();
                }
            }
            else if (nom == "note1") std::cout << "'alphabetatango'";
            else if (nom == "note2") std::cout << "'noiamyourfather'";
            else if (nom == "carte" && moteur_repare && niveau == 2 && num_salle == 0)
            {
                std::cout << "Vous donnez la carte au Lieutenant Brody Detmer.\n";
                std::cout << "- Merci, Commandant ! Nous pouvons partir.\n";
                inventaire.erase(position);

                bool carte = std::find(inventaire.begin(), inventaire.end(), "carte") != inventaire.end();
                bool potion = std::find(inventaire.begin(), inventaire.end(), "potion") != inventaire.end();
                if (std::find(objets_pris.begin(), objets_pris.end(), "carte") != objets_pris.end() && !carte && std::find(objets_pris.begin(), objets_pris.end(), "potion") != objets_pris.end() && !potion)
                {
                    if (std::find(objets_pris.begin(), objets_pris.end(), "pistolet") != objets_pris.end())
                    {
                        std::cout << "Le Spacerunner peut (enfin) décoller. Parlez au pilote pour enclencher la procédure.\n";
                        decollage_possible = true;
                    }
                    else arme();
                }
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
            else if (nom == "poulpe" && niveau == 2 && num_salle == 17 && (std::find(objets_pris.begin(), objets_pris.end(), "bol") != objets_pris.end()) && std::find(inventaire.begin(), inventaire.end(), "bol") == inventaire.end())
            {
                std::cout << "Vous déposez le poulpe dans le bol.\n";
                inventaire.erase(position);

                bool poudre = std::find(inventaire.begin(), inventaire.end(), "poudre") != inventaire.end();
                bool poudre_pris = std::find(objets_pris.begin(), objets_pris.end(), "poudre") != objets_pris.end();
                bool feuilles = std::find(inventaire.begin(), inventaire.end(), "feuilles") != inventaire.end();
                bool feuilles_pris = std::find(objets_pris.begin(), objets_pris.end(), "feuilles") != objets_pris.end();
                bool eau = std::find(inventaire.begin(), inventaire.end(), "eau") != inventaire.end();
                bool eau_pris = std::find(objets_pris.begin(), objets_pris.end(), "eau") != objets_pris.end();
                bool poulpe = std::find(inventaire.begin(), inventaire.end(), "poulpe") != inventaire.end();
                bool poulpe_pris = std::find(objets_pris.begin(), objets_pris.end(), "poulpe") != objets_pris.end();
                if (poudre_pris && !poudre && feuilles_pris && !feuilles && eau_pris && !eau && poulpe_pris && !poulpe)
                {
                    micro_ondes();
                    objets_pris.push_back("potion");
                    inventaire.push_back("potion");
                    if (std::find(objets_pris.begin(), objets_pris.end(), "pistolet") == objets_pris.end()) arme();
                }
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
                std::getline(std::cin, mdp);
                afficher_dossier(mdp);
                valeur_entree = true;
            }
            else if (nom == "potion" && niveau == 2 && num_salle == 0)
            {
                std::cout << "Vous donnez le bol de potion à votre Officier en Second.\n";
                std::cout << "- Merci, Commandant ! Me voilà rassurée !\n";
                inventaire.erase(position);

                bool carte = std::find(inventaire.begin(), inventaire.end(), "carte") != inventaire.end();
                bool potion = std::find(inventaire.begin(), inventaire.end(), "potion") != inventaire.end();
                if (std::find(objets_pris.begin(), objets_pris.end(), "carte") != objets_pris.end() && !carte && std::find(objets_pris.begin(), objets_pris.end(), "potion") != objets_pris.end() && !potion)
                {
                    if (std::find(objets_pris.begin(), objets_pris.end(), "pistolet") != objets_pris.end())
                    {
                        std::cout << "Le Spacerunner peut (enfin) décoller. Parlez au pilote pour enclencher la procédure.\n";
                        decollage_possible = true;
                    }
                    else arme();
                }
            }
            else if (nom == "pistolet")
            {
                // todo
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
            else utiliser_default();
        }
        else std::cout << "Il n'y a pas de '" << nom << "' dans l'inventaire.\n";
    }





    /*else if (nom == "chocolat" && chocolat)
    {
        std::cout << "Vous mangez le chocolat. C'est très bon, mais vous vous dites que cela ne va pas vous servir à grand chose...\n";
        chocolat = false;
    }
    else if (nom == "cle" && cle)
    {
        if (niveau == 1 && num_salle == 1)
        {
            std::cout << "Vous déverouillez la porte sud.\n";
            cle = false;
            acces_cuisines = true;
        }
        else { utiliser_default(); }
    }
    else if (nom == "journal" && journal)
    {
        if (niveau == 1 && num_salle == 1)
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
                journal = false;
                acces_trone = true;
            }
        }
        else { utiliser_default(); }
    }
    else if (nom == "gant" && gant) { std::cout << "Vous ne pouvez pas utiliser cet objet ici.\n"; }
    else if (nom == "cle1" && cle1)
    {
        if (niveau == 2 && num_salle == 18)
        {
            std::cout << "Vous incérez la clé magnétique dans une fente située à côté de la porte.\n";
            cle1 = false;
            acces_salle19 = true;
        }
        else { utiliser_default(); }
    }
    else if (nom == "cle2" && cle2)
    {
        if (niveau == 2 && num_salle == 2)
        {
            std::cout << "Vous incérez la clé magnétique dans une fente située à côté de la porte.\n";
            cle2 = false;
            acces_salle3 = true;
        }
        else { utiliser_default(); }
    }
    else if (nom == "cle3" && cle3)
    {
        if (niveau == 2 && num_salle == 3)
        {
            std::cout << "Vous incérez la clé magnétique dans une fente située à côté de la porte nord.\n";
            cle3 = false;
            acces_salle4 = true;
        }
        else { utiliser_default(); }
    }
    else if (nom == "cle4" && cle4)
    {
        if (niveau == 2 && num_salle == 13)
        {
            std::cout << "Vous incérez la clé magnétique dans une fente située près de la porte de la salle d'eau des femmes.\n";
            cle4 = false;
            acces_femmes = true;
        }
        else { utiliser_default(); }
    }
    else if (nom == "tube" && tube)
    {
        if (niveau == 2 && num_salle == 23)
        {
            if (couvercle_pris)
            {
                std::cout << "Vous retirez délicatement le tube abîmé du compartiment et insérez le tube neuf jusqu'à ce que vous entendez un 'clic'.\n";
                std::cout << "Vous jetez le tube abîmé dans une caisse prévue à cet effet.\n";
                std::cout << "Il faut maintenant nettoyer le compartiment pour enlever toutes les poussières susceptibles d'endommager les autres tubes.\n";
                tube = false;
                tube_change = true;
            }
            else { std::cout << "Le compartiment est fermé !\n"; }
        }
        else { utiliser_default(); }
    }
    else if (nom == "bol" && bol)
    {
        if (niveau == 2 && num_salle == 17)
        {
            std::cout << "Vous ouvrez le four à micro-ondes et déposez le bol à l'intérieur.\n";
            bol = false;
        }
        else { utiliser_default(); }
    }
    else if (nom == "poudre" && poudre)
    {
        if (niveau == 2 && num_salle == 17 && bol_pris && !bol)
        {
            std::cout << "Vous versez la poudre dans le bol.\n";
            poudre = false;
            if (poudre_pris && !poudre && feuilles_pris && !feuilles && eau_pris && !eau && poulpe_pris && !poulpe)
            {
                micro_ondes();
                potion_pris = true;
                potion = true;
                if (!pistolet_pris) { arme(); }
            }
        }
        else { utiliser_default(); }
    }
    else if (nom == "feuilles" && feuilles)
    {
        if (niveau == 2 && num_salle == 17 && bol_pris && !bol)
        {
            std::cout << "Vous déposez les feuilles dans le bol.\n";
            feuilles = false;
            if (poudre_pris && !poudre && feuilles_pris && !feuilles && eau_pris && !eau && poulpe_pris && !poulpe)
            {
                micro_ondes();
                potion_pris = true;
                potion = true;
                if (!pistolet_pris) { arme(); }
            }
        }
        else { utiliser_default(); }
    }
    else if (nom == "eau" && eau)
    {
        if (niveau == 2 && num_salle == 17 && bol_pris && !bol)
        {
            std::cout << "Vous versez l'eau dans le bol.\n";
            eau = false;
            if (poudre_pris && !poudre && feuilles_pris && !feuilles && eau_pris && !eau && poulpe_pris && !poulpe)
            {
                micro_ondes();
                potion_pris = true;
                potion = true;
                if (!pistolet_pris) { arme(); }
            }
        }
        else { utiliser_default(); }
    }
    else if (nom == "note1" && note1) { std::cout << "'alphabetatango'"; }
    else if (nom == "note2" && note2) { std::cout << "'noiamyourfather'"; }
    else if (nom == "carte" && carte && moteur_repare)
    {
        if (niveau == 2 && num_salle == 0)
        {
            std::cout << "Vous donnez la carte au Lieutenant Brody Detmer.\n";
            std::cout << "- Merci, Commandant ! Nous pouvons partir.\n";
            carte = false;
            if (carte_pris && !carte && potion_pris && !potion)
            {
                if (pistolet_pris)
                {
                    std::cout << "Le Spacerunner peut (enfin) décoller. Parlez au pilote pour enclencher la procédure.\n";
                    decollage_possible = true;
                }
                else { arme(); }
            }
        }
        else { utiliser_default(); }
    }
    else if (nom == "serviette" && serviette)
    {
        if (niveau == 2 && num_salle == 23 && tube_change)
        {
            std::cout << "Vous nettoyez le compartiment avec la serviette. Une fois que vous avez terminé, vous jetez la serviette dans une poubelle.\n";
            std::cout << "Tout est propre ! Il ne vous reste plus qu'à fermer le compartiment.\n";
            serviette = false;
            compartiment_nettoye = true;
        }
        else { utiliser_default(); }
    }
    else if (nom == "liste" && liste) { std::cout << "'Au milieu de la Mer, vivait un Kraken près d'une île Arboricole, avec du sable pareil à du Sucre...'\n"; }
    else if (nom == "pied-de-biche" && pied_de_biche)
    {
        if (niveau == 2 && num_salle == 15)
        {
            if (acces_cuisines2) { std::cout << "La porte est déjà ouverte !\n"; }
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
                pied_de_biche = false;
                couvercle_debloque = true;
            }
            else { std::cout << "Vous avez l'intuition qu'il faut utiliser cet objet autre part avant de réparer le moteur...\n"; }
        }
        else { utiliser_default(); }
    }
    else if (nom == "pain" && pain)
    {
        if (niveau == 2 && num_salle == 22)
        {
            std::cout << "Vous saisissez votre morceau de pain et le lancez à l'autre bout de la pièce.\n";
            std::cout << "- Hé, Félicie ! Attrape !\n";
            std::cout << "Le chat bondit en miaulant, attrape le quignon et se sauve.\n";
            pain = false;
            chat_parti = true;
        }
        else { utiliser_default(); }
    }
    else if (nom == "poulpe" && poulpe)
    {
        if (niveau == 2 && num_salle == 17 && bol_pris && !bol)
        {
            std::cout << "Vous déposez le poulpe dans le bol.\n";
            poulpe = false;
            if (poudre_pris && !poudre && feuilles_pris && !feuilles && eau_pris && !eau && poulpe_pris && !poulpe)
            {
                micro_ondes();
                potion_pris = true;
                potion = true;
                if (!pistolet_pris) { arme(); }
            }
        }
        else { utiliser_default(); }
    }
    else if (nom == "dossiers" && dossiers)
    {
        std::cout << "Quel dossier voulez-vous consulter ? [1/2/3/4/5/6]\n";
        std::cout << "1. Commandant Lance Meredith\n";
        std::cout << "2. Lieutenant Commandeur Sugar van Houten\n";
        std::cout << "3. Lieutenant Benjamin Wong\n";
        std::cout << "4. Lieutenant Brody Detmer\n";
        std::cout << "5. Lieutenant Amelia D. Brett\n";
        std::cout << "6. Lieutenant Edgar Lawrence\n";
        std::getline(std::cin, mdp);
        afficher_dossier(mdp);
        valeur_entree = true;
    }
    else if (nom == "potion" && potion)
    {
        if (niveau == 2 && num_salle == 0)
        {
            std::cout << "Vous donnez le bol de potion à votre Officier en Second.\n";
            std::cout << "- Merci, Commandant ! Me voilà rassurée !\n";
            potion = false;
            if (carte_pris && !carte && potion_pris && !potion)
            {
                if (pistolet_pris)
                {
                    std::cout << "Le Spacerunner peut (enfin) décoller. Parlez au pilote pour enclencher la procédure.\n";
                    decollage_possible = true;
                }
                else { arme(); }
            }
        }
        else { utiliser_default(); }
    }
    else if (nom == "pistolet" && pistolet)
    {
        // todo
        std::cout << "Vous ne pouvez pas utiliser cet objet ici. C'est trop dangereux.\n";
    }
    else if (nom == "couvercle" && couvercle)
    {
        if (niveau == 2 && num_salle == 23 && compartiment_nettoye)
        {
            if (compartiment_nettoye)
            {
                std::cout << "Vous remettez le couvercle en place.\n";
                std::cout << "Au bout de quelques minutes, vous entendez un vrombissement provenant du moteur.\n";
                std::cout << "Vous entendez la voix de Sugar van Houten à travers votre communicateur.\n";
                std::cout << "- Commandant, mon tableau de bord indique que le moteur supralumique fonctionne. Vous confirmez ?\n";
                std::cout << "- Oui, je vais annoncer la bonne nouvelle à tout le monde sur la passerelle.\n";
                std::cout << "- Très bien, Commandant. On vous attend.\n";
                couvercle = false;
                moteur_repare = true;
            }
            else { std::cout << "Ne brûlez pas les étapes !\n"; }
        }
        else { utiliser_default(); }
    }
    else { std::cout << "Il n'y a pas de '" << nom << "' dans l'inventaire.\n"; }*/
}