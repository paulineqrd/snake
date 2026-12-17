# RAPPORT DE PROJET C++ : SNAKE

Jeu Snake en console. Le serpent se déplace sur un plateau, mange de la nourriture pour marquer des points, et la partie s'arrête s'il touche un mur ou son propre corps.

## 1. Organisation du code

### 1.1 Fichiers

| Fichier | Rôle |
| --- | --- |
| `src/main.cpp` | Menu, boucle de jeu, règles |
| `src/position.hpp` | Une case du plateau (`x`, `y`) |
| `src/snake.hpp` / `src/snake.cpp` | Le serpent, sa direction, les modificateurs, le déplacement |
| `src/game.hpp` / `src/game.cpp` | Le plateau, la partie, la nourriture, les collisions, la fin |
| `src/render.hpp` / `src/render.cpp` | L'affichage du plateau |
| `CMakeLists.txt` | Compilation et lien avec `terminal_ctrl` |

### 1.2 Structure

Le jeu est découpé en petites structures :

- `Position` : une case.
- `Board` : largeur et hauteur du plateau.
- `Snake` : le corps (un `std::vector` de positions, la tête en premier), la direction, le score et le modificateur en cours.
- `Modifier` : nom, symbole, position, durée et état actif ou non.
- `Game` : le plateau, le serpent, la nourriture et un booléen `running`.

Le demi-tour direct est interdit : si la nouvelle direction est l'opposé de l'actuelle, elle est ignorée.

### 1.3 Fonctions

- `make_snake` crée un serpent de 3 cases au centre.
- `handle_snake_input` lit une flèche sans bloquer le jeu.
- `next_head_position` et `move_snake` calculent la case suivante et décalent le corps. Si le serpent mange, une case est ajoutée à la queue.
- `update` gère une frame : durée du modificateur, déplacement, murs, nourriture, modificateur, collision avec soi-même.
- `spawn_food` et `spawn_modifier` placent un objet sur une case libre.
- `collides_with_itself` compare la tête au reste du corps.
- `render` dessine le terrain, la tête, le corps, la nourriture et le modificateur.
- `finish_game` affiche *Game Over* et le score.

## 2. Améliorations

En plus du Snake de base :
- **Règles du jeu** accessibles depuis le menu.
- **Trois modificateurs**, qui apparaissent sur le plateau et durent 5 secondes :
  - `x` **Freeze** : le serpent marque les points en mangeant, mais ne grandit pas.
  - `^` **Ghost** : le serpent traverse les murs (et réapparaît de l'autre côté) et ne meurt pas en touchant son corps. Plus, le terrain passe de `#` à `-` et `|`.
  - `~` **Slow** : le serpent avance plus lentement.

## 3. Problèmes rencontrés

**Les murs "tuaient" trop tôt.**  
Dans la fonction `is_inside`, j'acceptais les cases du bord avec <=. Le serpent mourait alors qu'il était encore sur le plateau. J'ai remplacé <= par <, pour que seules les cases hors du plateau comptent comme un mur.

**Le serpent "traversait" la nourriture.**  
Je lisais la touche pendant le déplacement, et je testais la nourriture sur la mauvaise case (parfois après le mouvement, parfois avant la nouvelle direction). J'ai donc sorti la lecture du clavier de `move_snake` et je l'ai mise dans `handle_snake_input`, appelée au début de `update`. Je calcule d'abord la prochaine case, je la compare à la nourriture, puis je déplace le serpent.

**La partie ne s'arrêtait pas après une défaite.**  
Quand la partie était finie, dans `update`, je mettais `game.running` à faux, mais la boucle de `main` utilisait une autre variable et continuait. L'écran *Game Over* était effacé tout de suite. J'ai branché la boucle sur `game.running`. Juste après `update`, si la partie est finie, je sors de la boucle avec `break` avant `render`. Ensuite j'appelle `finish_game` et j'attends la touche Entrée avec `std::cin`, pour que le score reste affiché.

**Le modificateur Ghost sortait du plateau.**  
Avec Ghost, je désactivais le test des murs, mais je ne changeais pas la position. La tête partait donc en négatif ou au-delà de la taille du plateau, et l'affichage plantait. Avant de tester les murs, si Ghost est actif, je ramène la prochaine case de l'autre côté : si x vaut -1, je le mets à width - 1, et s'il dépasse la largeur, je le remets à 0. Je fais la même chose pour y.

