# Shoot'em up

Jeu de tir vertical en 2D écrit en C++ 23 moderne avec la bibliothèque SDL3.

Le joueur pilote un vaisseau en bas de l'écran et détruit les ennemis qui descendent.
Il perd une vie quand un ennemi le touche ou atteint le bas de l'écran.

## Compiler et lancer

Prérequis :

- un compilateur qui gère les modules C++ et `import std` (Clang avec libc++) ;
- CMake 3.29 ou plus récent et Ninja ;
- SDL3 installée (par exemple `brew install sdl3` sur macOS).

La bibliothèque nlohmann/json (meilleurs scores) et Catch2 (tests) sont téléchargées automatiquement par CMake.

```bash
cmake -S . -B build -G Ninja
cmake --build build --target shootemup
./build/shootemup
```

Le dossier `assets/` est copié à côté de l'exécutable à chaque compilation.

## Commandes

| Touche | Action |
|---|---|
| Flèches | Déplacer le vaisseau ; choisir une option dans les menus |
| Espace | Tirer |
| Entrée | Valider le choix du menu |
| P | Mettre en pause ou reprendre |
| Échap | Quitter le jeu |

## Règles du jeu

- Le joueur commence avec 3 vies. La partie est perdue quand il n'en a plus.
- Chaque ennemi détruit rapporte des points ; les ennemis apparaissent de plus en plus vite.
- Un ennemi détruit a 20 % de chances de lâcher un bonus.

### Les ennemis

| Ennemi | Taille | Vies | Points | Déplacement |
|---|---|---|---|---|
| Petit | 25 × 25 | 1 | 10 | Rapide, en zigzag |
| Moyen | 40 × 40 | 2 | 20 | Tout droit |
| Gros | 60 × 60 | 3 | 30 | Lent, tout droit |

### Les bonus

| Bonus | Effet |
|---|---|
| Vie supplémentaire | Une vie en plus (5 au maximum) |
| Tir triple | Trois tirs à la fois pendant 5 secondes |
| Tir à cinq | Cinq tirs à la fois pendant 5 secondes |
| Bouclier | Le vaisseau ne perd pas de vie en cas de contact pendant 5 secondes |
| Vitesse | Le vaisseau se déplace 1,5 fois plus vite pendant 5 secondes |
| Ralenti | Les ennemis vont deux fois moins vite pendant 5 secondes |
| Bombe | Détruit tous les ennemis à l'écran et rapporte leurs points |

### Les modes de jeu

| Mode | Particularité |
|---|---|
| Facile | Ennemis plus lents et moins nombreux |
| Moyen | Réglages de référence |
| Difficile | Ennemis plus rapides et plus nombreux |
| Mort subite | Comme Difficile, avec une seule vie |
| Contre la montre | Marquer le plus de points en 60 secondes |
| Sans bonus | Aucun ennemi ne lâche de bonus |
| Vague infernale | Uniquement des gros ennemis, rapides et très nombreux |

Le meilleur score de chaque mode est enregistré dans le fichier `best_scores.json`.

## Architecture

Le code est découpé en modules C++ (`.ixx` pour l'interface, `.cpp` pour l'implémentation), rangés par rôle :

| Dossier | Rôle | Classes |
|---|---|---|
| `src/platform/` | Tout ce qui parle à SDL | `SdlContext`, `Window`, `Texture`, `Input` |
| `src/game/` | La logique du jeu | `Application`, `Spawner`, `ItemSpawner`, `CollisionManager`, `GameSession`, `BestScores` |
| `src/entities/` | Les objets du jeu | `Player`, `Projectile`, `Item`, `Enemy`, `SmallEnemy`, `MediumEnemy`, `BigEnemy` |
| `src/math/` | Structures simples | `Vector2`, `Rectangle`, `Color` |

Seules les classes de `platform/` utilisent SDL : le reste du jeu passe par elles.
Les ressources SDL (fenêtre, moteur de rendu, textures) sont libérées automatiquement par des `std::unique_ptr` (principe RAII).

### Diagramme de classes

```mermaid
classDiagram
    direction TB

    class Application {
        -SdlContext sdlContext_
        -Window window_
        -Input input_
        -Player player_
        -vector~unique_ptr~Enemy~~ enemies_
        -vector~Projectile~ projectiles_
        -vector~Item~ items_
        -GameSession session_
        -BestScores bestScores_
        -GameState gameState_
        -bool isRunning_
        +run()
        -handleEvents()
        -update(float deltaSeconds)
        -handleCollisions()
        -removeDeadObjects()
        -render()
    }

    class SdlContext {
        +SdlContext()
    }
    class Window {
        -unique_ptr~SDL_Window~ window_
        -unique_ptr~SDL_Renderer~ renderer_
        +clear()
        +loadTexture(fileName) Texture
        +drawTexture(texture, rectangle)
        +drawText(text, x, y, scale)
        +present()
    }
    class Texture {
        -unique_ptr~SDL_Texture~ texture_
        +get() SDL_Texture*
    }
    class Input {
        +update()
        +firePressed() bool
        +pausePressed() bool
        +quitRequested() bool
    }

    class Spawner {
        +spawnEnemies(float deltaSeconds, enemies)
        +reset(float minimumSpawnInterval, bool onlyBigEnemies)
    }
    class ItemSpawner {
        +dropItems(enemies, items)
    }
    class CollisionManager {
        +handleProjectilesHitEnemies(projectiles, enemies) int
        +isPlayerHit(player, enemies) bool
        +collectItems(player, items) vector~ItemType~
    }
    class GameSession {
        -int lives_
        -int score_
        +addPoints(int points)
        +loseLife()
        +isOver() bool
    }
    class BestScores {
        -map~string, int~ scores_
        +get(difficulty) int
        +submit(difficulty, int score) bool
    }

    class Player {
        +update(float directionX, float directionY, float deltaSeconds)
        +getBounds() Rectangle
        +activateShield()
        +activateTripleShot()
    }
    class Projectile {
        +update(float deltaSeconds)
        +getBounds() Rectangle
        +destroy()
    }
    class Item {
        -ItemType type_
        +update(float deltaSeconds)
        +getItemType() ItemType
    }
    class Enemy {
        -float speed_
        -int health_
        -int points_
        +update(float deltaSeconds) virtual
        +hit()
        +destroy()
        +getBounds() Rectangle
        #moveHorizontally(float distance)
    }
    class SmallEnemy {
        -float zigzagTimer_
        +update(float deltaSeconds) override
    }
    class MediumEnemy
    class BigEnemy

    Application *-- SdlContext
    Application *-- Window
    Application *-- Input
    Application *-- "14" Texture
    Application *-- Spawner
    Application *-- ItemSpawner
    Application *-- CollisionManager
    Application *-- GameSession
    Application *-- BestScores
    Application *-- Player
    Application *-- "0..*" Projectile
    Application *-- "0..*" Item
    Application *-- "0..*" Enemy

    Enemy <|-- SmallEnemy
    Enemy <|-- MediumEnemy
    Enemy <|-- BigEnemy

    Window ..> Texture : crée
    Spawner ..> Enemy : crée
```

### La boucle de jeu

`main` crée un objet `Application` et appelle `run()`. Tant que `isRunning_` vaut `true`, chaque tour de boucle :

1. mesure le temps écoulé depuis le tour précédent (`deltaSeconds`) : toutes les vitesses sont en pixels par seconde et sont multipliées par ce temps, pour que le jeu tourne à la même vitesse sur n'importe quel ordinateur ;
2. `handleEvents()` : lit les touches grâce à `Input` et crée les projectiles quand le joueur tire ;
3. `update()`, seulement pendant une partie : déplace les objets, gère les collisions, les vies, la fin de partie, supprime les objets détruits et fait apparaître de nouveaux ennemis ;
4. `render()` : dessine le fond, les objets, le score et les vies avec `Window` ;
5. attend 16 millisecondes, soit environ 60 images par seconde.

`isRunning_` passe à `false` quand on ferme la fenêtre ou qu'on appuie sur Échap.

### Héritage et polymorphisme

`Enemy` est la classe mère des trois types d'ennemis. Sa fonction `update()` est `virtual` :

- `SmallEnemy` la redéfinit avec `override` pour descendre en zigzag ;
- `MediumEnemy` et `BigEnemy` gardent celle d'`Enemy` et descendent tout droit ; ils ne changent que les caractéristiques (taille, vies, vitesse, points).

`Application` range les ennemis dans un `std::vector<std::unique_ptr<Enemy>>` : la même boucle appelle `enemy->update()` et la bonne version est choisie selon le vrai type de l'ennemi. Le destructeur d'`Enemy` est virtuel pour que chaque ennemi soit correctement détruit.

## Sprites

Les images du dossier `assets/` sont des PNG générés par le script `tools/generate_sprites.py`, à partir de grilles de caractères où chaque caractère est un pixel :

```bash
python3 tools/generate_sprites.py
```

Au démarrage, chaque image est chargée une seule fois dans un objet `Texture`, puis dessinée à la position et à la taille de l'objet (`getBounds()`).

## Tests

Les tests unitaires utilisent Catch2 :

```bash
cmake --build build --target tests
ctest --test-dir build
```
