# Les Aventures du Commandant Meredith et de la Princesse d'Iota Mira

Un jeu d'aventure textuel en français, écrit en C++, qui se joue dans la console Windows.

> An 100 000. Douze princesses ont disparu aux quatre coins de la Voie Lactée. Vous incarnez Lance Meredith, commandant des Uniformes rouges, en permission sur Iota Mira pour fêter le Nouvel An auprès de votre fiancée, la Princesse Roryn. Mais vous êtes inquiet pour elle...

Explorez le palais royal puis votre vaisseau, le Spacerunner, parlez aux personnages, ramassez des objets et résolvez des énigmes pour partir à la rescousse de la Princesse.

## État du projet

- **Niveau 1** : le palais royal. Terminé.
- **Niveau 2** : le Spacerunner. Terminé.
- **Niveau 3** : en cours d'écriture. Pour l'instant, le jeu s'arrête après le décollage du Spacerunner.

## Jouer

Le jeu fonctionne sous **Windows**, **Linux** et **Mac**.

### Sous Windows

Ce qu'il faut installer :

- Le compilateur C++ de Microsoft : [Build Tools for Visual Studio](https://visualstudio.microsoft.com/downloads/) (dans « Tools for Visual Studio »), avec la charge de travail **Développement Desktop en C++**.
  Visual Studio Community convient aussi.
- [Visual Studio Code](https://code.visualstudio.com/) avec l'extension **C/C++** de Microsoft (facultatif, mais c'est le plus simple).

Compiler et lancer :

**Avec VS Code** : ouvrez le dossier du projet et appuyez sur **F5**. Le jeu est compilé puis s'ouvre dans une fenêtre de console.

**Sans VS Code** : lancez `.vscode\build.bat` depuis une invite de commandes, puis `build\TextAdventure.exe`.

### Sous Linux ou Mac

Il faut un compilateur C++ récent (g++ 10 ou plus, ou clang 14 ou plus ; sur Mac, il est fourni avec les outils en ligne de commande de Xcode : `xcode-select --install`). Puis, dans le dossier du jeu :

```sh
make
build/TextAdventure
```

## Commandes

Majuscules et accents sont acceptés : `Utiliser Clé1` et `utiliser cle1` reviennent au même.

| Commande | Effet |
|---|---|
| `nord`, `sud`, `est`, `ouest` | Se déplacer |
| `regarder` | Décrire la pièce |
| `parler` | Parler à une personne présente |
| `prendre` | Ramasser un objet présent dans la pièce |
| `inventaire` | Afficher l'inventaire |
| `examiner <objet>` | Décrire un objet de l'inventaire |
| `utiliser <objet>` | Utiliser un objet de l'inventaire |
| `aide` | Afficher la liste des commandes |
| `sauvegarder` | Enregistrer la partie (dans le fichier `sauvegarde.txt`) |
| `charger` | Reprendre la partie enregistrée |
| `quitter` | Quitter le jeu (pensez à sauvegarder avant !) |

## Organisation du code

Le jeu est organisé **par salle** : tout ce qui concerne une salle (sa description, ses sorties, ce qu'on peut y prendre, y dire et y utiliser) est regroupé au même endroit.

| Fichier | Rôle |
|---|---|
| `niveau1.cpp` | Les salles du niveau 1 (le palais) |
| `niveau2.cpp` | Les salles du niveau 2 (le Spacerunner) |
| `salle.h` | Ce qu'est une salle : ses sorties et les actions possibles quand le joueur s'y trouve |
| `commandes.cpp` | Transmet chaque commande à la salle où se trouve le joueur ; objets utilisables partout |
| `affichage.cpp` | Textes qui ne dépendent pas de la salle : aide, introductions, inventaire, dossiers médicaux |
| `saisie.cpp` | Lecture de ce que tape le joueur, mis en minuscules et sans accents |
| `sauvegarde.cpp` | Commandes `sauvegarder` et `charger` |
| `systeme.cpp` | Ce qui dépend du système (Windows, Linux, Mac) : couleur du texte, accents |
| `global.cpp` / `global.h` | État de la partie et fonctions pour manipuler l'inventaire |
| `main.cpp` | Accueil, boucle de lecture des commandes, écran de fin |

Les sorties d'une salle sont décrites par un tableau : pour chaque direction, le message affiché, la salle d'arrivée et, si la porte est fermée, la variable qui l'ouvre. Par exemple :

```cpp
static const Sortie sorties_couloir_etage3[] = {
	{ "sud",   "Vous pénétrez dans l'ascenseur...\n\n", ASCENSEUR },
	{ "ouest", "Vous prenez la porte ouest...\n", SALLE_DE_VIE_OFFICIERS, &acces_salle_de_vie_officiers },
	{ "est",   "Vous prenez la porte est...\n", SALLE_DE_VIE_LIEUTENANTS },
};
```

Une direction absente du tableau affiche le message `ailleurs` de la salle (« Il n'y a pas de porte dans cette direction. »). Une salle au comportement particulier (un garde qui bloque le passage, l'ascenseur...) ajoute une fonction `aller`, essayée avant le tableau.

Chaque niveau liste aussi ses variables d'état (portes ouvertes, énigmes résolues...) dans un tableau `variables`, pour la sauvegarde. Une nouvelle variable doit y être ajoutée, sinon elle ne sera pas enregistrée.

Pour écrire le niveau 3 :

1. Créer `niveau3.h` et `niveau3.cpp` sur le modèle des deux autres.
2. Les brancher dans `salle_actuelle()` (`commandes.cpp`), puis dans `groupes()` et `salle_existe()` (`sauvegarde.cpp`).
3. Remplacer la fin provisoire du jeu dans `decollage()` (`niveau2.cpp`).

## Tests

⚠️ **Attention, spoilers !** Le dossier `tests/` contient la solution complète du jeu.

Après avoir compilé, `powershell -File tests\tester.ps1` (ou `pwsh tests/tester.ps1` sous Linux et Mac) rejoue automatiquement les parties de `tests/` et vérifie qu'elles se terminent par la victoire. Pratique pour vérifier qu'une modification n'a pas rendu le jeu impossible à finir.

GitHub fait aussi ces vérifications à chaque envoi, sous Windows, Linux et Mac (voir l'onglet *Actions* du dépôt).

## Crédits

- Scénario et programmation : Jo
- Testeurs : Papa et A.

Vous avez trouvé un bug ou une faute d'orthographe ? N'hésitez pas à ouvrir une *issue* !
