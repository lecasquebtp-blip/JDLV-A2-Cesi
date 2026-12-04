# Jeu de la vie

Notre projet de POO en C++ : une simulation du jeu de la vie de Conway

Le principe : une grille de cellules, vivantes ou mortes, qui évolue à chaque tour.
- Une cellule vivante reste en vie si elle a 2 ou 3 voisines vivantes, sinon elle meurt.
- Une cellule morte devient vivante si elle a exactement 3 voisines vivantes.

## Compiler (WSL / Linux)

Il faut `clang++`, `make` et la bibliothèque SFML (pour la fenêtre) :

```bash
sudo apt install clang make libsfml-dev
make
```

Ça crée l'exécutable main

## Lancer

```bash
./main <fichier> [mode] [nb_iterations] [delai_ms]
```

- `fichier` : l'état de départ (voir plus bas pour le format)
- `mode` : `console` (par défaut) ou `graphique`
- `nb_iterations` : le nombre maximum de tours (100 par défaut)
- `delai_ms` : la pause entre deux tours en mode graphique, en millisecondes (100 par défaut)

La simulation s'arrête quand plus rien ne bouge ou quand on atteint le nombre de tours max, ou quand on ferme la fenêtre.

Quelques exemples :

```bash
./main exemples/planeur.txt # dans le terminal
./main exemples/planeur.txt graphique 200 100 # dans une fenêtre
./main exemples/obstacles.txt graphique 50 200 # avec des obstacles
```

Dans la fenêtre : **Fleche du haut** pour aller plus vite, **Fleche du bas** pour ralentir, **Échap** pour quitter. Les touches **1 à 5** choisissent un motif (planeur, clignotant, bloc, crapaud, canon) et un **clic gauche** le pose sur la grille, à l'endroit cliqué. À la fin, la dernière grille reste affichée jusqu'à ce qu'on ferme la fenêtre.

Pour pouvoir poser des motifs longtemps, il vaut mieux mettre un grand nombre de tours (par exemple `./main exemples/clignotant.txt graphique 100000 100`). En mode fenêtre, la simulation ne s'arrête pas quand la grille est stable, pour qu'on puisse encore ajouter des motifs.

À chaque tour, la grille est aussi enregistrée dans un dossier `<nom du fichier>_out/` (par exemple `planeur_out/iteration_0.txt`), au même format que le fichier de départ.

## Le format des fichiers

```
5 7
0 0 0 0 0 0 0
0 1 1 1 0 2 0
0 0 0 0 0 0 0
0 2 0 1 1 1 0
0 0 0 0 0 0 0
```

La première ligne donne le nombre de **lignes** puis de **colonnes**. Ensuite, chaque case vaut `0` (morte), `1` (vivante) ou `2` (obstacle).

Des exemples sont dans `exemples/` : `planeur.txt`, `clignotant.txt`, `bloc.txt` et `obstacles.txt`.

## Les bonus

Nous avons suivis les bonus suivants :

- **`--torique`** : les bords de la grille se rejoignent
- **`--threads <n>`** : le calcul de chaque tour est réparti sur `n` threads
- **`--motif <nom> <lignes> <colonnes>`** : `planeur`, `clignotant`, `bloc`, `crapaud` et `canon`, placé au milieu d'une grille vide au départ. On peut aussi en poser pendant l'exécution avec les touches 1 à 5 et un clic (voir plus haut).
- **Les obstacles** ( etat `2`) : une case qui ne vit pas, ne meurt pas et ne bouge jamais, nous la considérons comme une cellule morte. `X` dans le terminal et en rouge dans la fenêtre.

Par exemple :

```bash
./main --motif canon 30 80 graphique 500 50 --torique --threads 4
```

## Les tests

```bash
./main --test
```

Ça lance nos tests unitaires (clignotant, bloc, planeur, grille torique, obstacle, threads, motifs…) et affiche `OK` ou `ECHEC` pour chacun. Le programme renvoie 0 si tout passe.

## Comment le code est organisé

| Fichiers | Ce qu'ils font |
|---|---|
| `CellState.h`, `AliveState.h`, `DeadState.h`, `ObstacleState.h` | les états possibles d'une cellule |
| `Cell` | une cellule, qui contient son état |
| `Grid` | la grille : compte les voisines, compare deux grilles, gère le mode torique |
| `Rule`, `ConwayRule` | la règle qui décide de l'état suivant d'une cellule |
| `Game` | la boucle de simulation |
| `View`, `ConsoleView`, `SfmlView` | l'affichage (terminal ou fenêtre) |
| `GridFileReader`, `GridFileWriter` | lire le fichier de départ et écrire les résultats |
| `Patterns` | les motifs prêts à l'emploi |
| `Tests` | les tests unitaires |
| `main.cpp` | lit les arguments et lance le tout |

## Conception

### Diagramme de classes

![Diagramme de classes](docs/diagramme_classes.png)

### Diagramme d'activité

![Diagramme d'activité](docs/diagramme_activite.png)

### Diagramme de séquence

![Diagramme de séquence](docs/diagramme_de_sequence.png)
