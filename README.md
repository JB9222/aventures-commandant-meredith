# Les Aventures du Commandant Meredith et de la Princesse d'Iota Mira

Un jeu d'aventure textuel en français, écrit en C++, qui se joue dans la console Windows.

> An 100 000. Douze princesses ont disparu aux quatre coins de la Voie Lactée. Vous incarnez Lance Meredith, commandant des Uniformes rouges, en permission sur Iota Mira pour fêter le Nouvel An auprès de votre fiancée, la Princesse Roryn. Mais vous êtes inquiet pour elle...

Explorez le palais royal puis votre vaisseau, le Spacerunner, parlez aux personnages, ramassez des objets et résolvez des énigmes pour partir à la rescousse de la Princesse.

## État du projet

- **Niveau 1** : le palais royal. Terminé.
- **Niveau 2** : le Spacerunner. Terminé.
- **Niveau 3** : en cours d'écriture. Pour l'instant, le jeu s'arrête après le décollage du Spacerunner.

## Jouer

Le jeu ne fonctionne que sous **Windows** (il utilise la console Windows pour afficher le texte en jaune).

### Ce qu'il faut installer

- Le compilateur C++ de Microsoft : [Build Tools for Visual Studio](https://visualstudio.microsoft.com/downloads/) (dans « Tools for Visual Studio »), avec la charge de travail **Développement Desktop en C++**.
  Visual Studio Community convient aussi.
- [Visual Studio Code](https://code.visualstudio.com/) avec l'extension **C/C++** de Microsoft (facultatif, mais c'est le plus simple).

### Compiler et lancer

**Avec VS Code** : ouvrez le dossier du projet et appuyez sur **F5**. Le jeu est compilé puis s'ouvre dans une fenêtre de console.

**Sans VS Code** : lancez `.vscode\build.bat` depuis une invite de commandes, puis `build\TextAdventure.exe`.

## Commandes

La console n'accepte que les commandes **en minuscules et sans accents** (tapez `cle1` pour la clé n°1).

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
| `quitter` | Quitter le jeu (il n'y a pas de sauvegarde !) |

## Organisation du code

| Fichier | Rôle |
|---|---|
| `main.cpp` | Accueil, lecture des commandes, écran de fin |
| `affichage.cpp` | Descriptions des salles, introductions, inventaire, dossiers médicaux |
| `deplacements.cpp` | Déplacements d'une salle à l'autre |
| `parler.cpp` | Dialogues |
| `prendre.cpp` | Objets à ramasser |
| `utiliser.cpp` | Utilisation des objets (énigmes) |
| `global.cpp` / `global.h` | État de la partie et fonctions pour manipuler l'inventaire |

## Tests

⚠️ **Attention, spoilers !** Le dossier `tests/` contient la solution complète du jeu.

Après avoir compilé, `powershell -File tests\tester.ps1` rejoue automatiquement les parties de `tests/` et vérifie qu'elles se terminent par la victoire. Pratique pour vérifier qu'une modification n'a pas rendu le jeu impossible à finir.

## Crédits

- Scénario et programmation : Jo
- Testeurs : Papa et A.

Vous avez trouvé un bug ou une faute d'orthographe ? N'hésitez pas à ouvrir une *issue* !
