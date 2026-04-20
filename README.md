# SHIP BATTLE

Jeu de Bataille Navale en C++ jouable dans le terminal. Le joueur humain affronte une IA dans un duel sur des grilles 10×10 avec des navires à placer et à couler.

```
                                     |__
                                     |\/
                                     ---
                                     / | [
                              !      | |||
                            _/|     _/|-++'
                        +  +--|    |--|--|_ |-
                     { /|__|  |/\__|  |--- |||__/
                    +---------------___[}-_===_.'____                 /\
                ____`-' ||___-{]_| _[}-  |     |_[___\==--            \/   _
 __..._____--==/___]_|__|_____________________________[___\==--____,------' .7
|                                                                      BB-61/
 \_________________________________________________________________________|
```

---

## Fonctionnalités

- Grilles 10×10 avec affichage côte à côte en temps réel
- Placement manuel des navires (joueur) avec validation des collisions et adjacences
- IA avec stratégie de chasse intelligente (random → hunting → direction)
- Symboles Unicode/ANSI colorés pour les états de la grille
- Animation ASCII au démarrage
- Bonus d'attaque si le tir touche un navire
- Option de rejouer en fin de partie

---

## Navires

| Navire       | Taille |
|--------------|--------|
| Carrier      | 5      |
| Battleship   | 4      |
| Cruiser      | 3      |
| Submarine    | 3      |
| Destroyer    | 2      |

---

## Légende des symboles

| Symbole | Signification        |
|---------|----------------------|
| `~`     | Eau (case vide)      |
| `•`     | Tir raté (miss)      |
| `X`     | Touché (hit)         |
| `■` / 🟥 | Navire coulé        |

---

## Prérequis

- Compilateur C++ (g++ recommandé, C++11 ou supérieur)
- Terminal avec support Unicode/ANSI (Linux / macOS / Windows Terminal)
- `make`

---

## Compilation & Lancement

```bash
# Compiler
make

# Lancer le jeu
./main

# Nettoyer les fichiers compilés
make clean
```

---

## Règles du jeu

1. **Placement** : le joueur place ses 5 navires en entrant la ligne, la colonne et l'orientation (H/V). Les navires ne peuvent pas se toucher ni se superposer.
2. **Tour par tour** : chaque joueur entre des coordonnées `(ligne, colonne)` pour attaquer la grille adverse.
3. **Bonus** : un tir qui touche accorde un tir supplémentaire immédiat.
4. **Victoire** : le premier joueur à couler tous les navires adverses gagne.

---

## Architecture

```
SHIPBATTLE/
├── main.cpp          # Point d'entrée
├── Makefile
├── include/
│   ├── player.hpp    # Classe abstraite Player
│   ├── humanplayer.hpp
│   ├── ai.hpp
│   ├── board.hpp
│   └── game.hpp
└── src/
    ├── player.cpp
    ├── humanplayer.cpp
    ├── ai.cpp
    ├── board.cpp
    └── game.cpp
```

### Diagramme de classes (UML simplifié)

```
    ┌──────────────────┐
    │      Board       │
    ├──────────────────┤
    │ grid[10][10]     │
    ├──────────────────┤
    │ placeShip()      │
    │ attack()         │
    │ hasShipsLeft()   │
    └──────────────────┘
             ▲
             │  (composition)
    ┌──────────────────────────┐
    │      Player (abstract)   │
    ├──────────────────────────┤
    │ name, board              │
    ├──────────────────────────┤
    │ placeShips() = 0         │
    │ getAttack()  = 0         │
    │ recordAttack() = 0       │
    │ hasLost()                │
    └──────────────────────────┘
          ▲               ▲
          │               │
 ┌──────────────┐   ┌──────────────┐
 │ HumanPlayer  │   │      ai      │
 ├──────────────┤   ├──────────────┤
 │ input clavier│   │ attackGrid   │
 │ placeShips() │   │ huntingCells │
 │ getAttack()  │   │ hitCells     │
 └──────────────┘   │ direction    │
                    └──────────────┘

    ┌──────────────────────────────┐
    │            Game              │
    ├──────────────────────────────┤
    │ human : Player*              │
    │ computer : Player*           │
    ├──────────────────────────────┤
    │ play()                       │
    └──────────────────────────────┘
```

---

## Stratégie de l'IA

L'IA fonctionne en trois modes progressifs :

1. **Random** — tire sur une case non encore attaquée au hasard.
2. **Hunting** — après un hit, ajoute les cases adjacentes à une liste de chasse et les explore.
3. **Direction** — après 2 hits alignés, détermine si le navire est horizontal ou vertical et continue dans cette direction jusqu'à couler le navire.

Quand un navire est coulé, l'IA réinitialise son état et retourne en mode random.

---

## Fonctions clés

```cpp
// Placement d'un navire avec validation (limites + collisions + adjacences)
bool Board::placeShip(int row, int col, int size, bool horizontal);

// Attaque avec détection de "coulé"
bool Board::attack(int row, int col, bool& shipSunk);

// Affichage côte à côte avec alignement ANSI/Unicode
void printBoardsSideBySide(const Board& left, bool leftShowShips,
                            const Board& right, bool rightShowShips);

// Enregistrement du tir IA + mise à jour de la stratégie de chasse
void ai::recordAttack(int row, int col, bool hit, bool shipSunk);
```

---

## Déploiement & distribution

Ship Battle est un jeu en console C++ — aucun serveur ni runtime externe requis.

### Compilation locale (Linux / macOS / WSL)

```bash
# 1. Cloner le repo
git clone https://github.com/fvlekk/Ship-Battle.git
cd Ship-Battle

# 2. Compiler
make

# 3. Jouer
./main
```

### Via Docker (aucun g++ requis)

```dockerfile
# Dockerfile minimal
FROM gcc:latest
WORKDIR /app
COPY . .
RUN make
CMD ["./main"]
```

```bash
docker build -t ship-battle .
docker run -it ship-battle
```

> Le flag `-it` est obligatoire pour avoir un terminal interactif.

### Prérequis

| Outil | Version minimum |
|-------|----------------|
| g++ | 7+ (C++11) |
| make | 3.81+ |
| Terminal | Support Unicode/ANSI (Linux, macOS, Windows Terminal) |

Sur Ubuntu/Debian :
```bash
sudo apt install g++ make
```

Sur macOS :
```bash
xcode-select --install
```

### Nettoyer les fichiers compilés

```bash
make clean
```

---

## Licence

Ce projet est distribué sous licence [MIT](LICENSE).
