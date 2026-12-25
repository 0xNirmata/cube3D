# cube3D

[English](README.md) | Français

Une vue à la première personne d'un labyrinthe lu dans un fichier de carte, rendue par raycasting en C avec la MiniLibX.

## Contexte

C'est un projet du cursus 42, réalisé en binôme.

## Fonctionnement

Le programme prend un fichier `.cub`. Avant la carte, il donne quatre textures de mur (`NO`, `SO`, `WE`, `EA`, chacune étant le chemin d'un fichier XPM de 128x128) et les couleurs du sol et du plafond (`F`, `C`, chacune au format `R,G,B`). La carte est une grille où `1` est un mur, `0` est le sol et `N`, `S`, `E` ou `W` est l'unique point de départ et la direction du regard du joueur. Les espaces sont autorisés pour les formes irrégulières.

Pour vérifier que la carte est fermée, le programme ajoute une bordure autour d'elle et lance un flood fill récursif depuis le point de départ. Si le remplissage atteint la bordure ou le complément d'une ligne courte, la carte est refusée.

À chaque image, un rayon est lancé pour chaque colonne de la fenêtre de 1920x1080. Un DDA (Digital Differential Analyzer) fait avancer le rayon d'une ligne de la grille à la suivante jusqu'à toucher un mur. La distance perpendiculaire à ce mur fixe la hauteur de la colonne, ce qui évite l'effet fisheye. La texture dépend du côté de la case touchée et de la direction du rayon, et les faces est et ouest sont assombries.

Le sprite du pistolet, un réticule et un compteur d'images par seconde sont dessinés par-dessus la vue. Le joueur ne peut pas entrer dans une case de mur.

## Dépendances

- Linux avec un affichage X11
- `gcc` et un compilateur C accessible sous le nom `cc`
- `make`, `ar`
- `git` et un accès réseau pour la première compilation
- Les bibliothèques de développement X11 et Xext
- La MiniLibX (`minilibx-linux`), téléchargée par le Makefile

## Compilation et utilisation

```sh
make
```

Le premier `make` clone [minilibx-linux](https://github.com/42Paris/minilibx-linux) dans `minilibx-linux/` et la compile, sans afficher sa sortie. Si cette compilation échoue, lancez `make fclean` avant de réessayer.

`make clean` supprime `obj/`. `make fclean` supprime aussi l'exécutable, les fichiers compilés de `libft/` et le dossier `minilibx-linux/`. `make re` recompile tout.

Lancez le programme depuis la racine du dépôt, car les chemins des textures sont relatifs à celle-ci.

```
./cub3D map.cub
```

Une salle rectangulaire avec quelques murs intérieurs, le joueur tourné vers l'est :

```sh
./cub3D maps/noclip_wall.cub
```

Une carte au contour irrégulier :

```sh
./cub3D maps/tests.cub
```

Une carte contenant le caractère `3`, refusée avec une erreur :

```sh
./cub3D maps/error.cub
```

| Touche                                | Action                         |
| ------------------------------------- | ------------------------------ |
| `W` ou flèche haut, `S` ou flèche bas | avancer, reculer               |
| `A`, `D`                              | pas de côté à gauche, à droite |
| flèche gauche, flèche droite          | tourner                        |
| espace                                | jouer l'animation du pistolet  |
| `Esc` ou fermeture de la fenêtre      | quitter                        |
