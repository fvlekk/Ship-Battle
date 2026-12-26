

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


╔══════════════════════════════════════════════════════════════════════════════╗
║          PROJET C++ : “BATTLESHIP” (BATAILLE NAVALE) – RAPPORT               ║
╚══════════════════════════════════════════════════════════════════════════════╝

┌──────────────────────────────────────────────────────────────────────────────┐
│ 1) OBJECTIF DU PROJET                                                        │
└──────────────────────────────────────────────────────────────────────────────┘
Ce projet consiste à réaliser un jeu de Bataille Navale en C++, jouable dans le
terminal. Le joueur humain affronte un joueur ordinateur (IA).
Objectif : détruire tous les navires adverses en entrant des coordonnées d’attaque
(ligne, colonne) sur une grille 10×10.

┌──────────────────────────────────────────────────────────────────────────────┐
│ 2) DIAGRAMME DE CLASSES (UML SIMPLIFIÉ)                                      │
└──────────────────────────────────────────────────────────────────────────────┘

    ┌──────────────────┐
    │      Board       │
    ├──────────────────┤
    │ grid[10][10]     │
    ├──────────────────┤
    │ placeShip(...)   │
    │ attack(...,sunk) │
    │ hasShipsLeft()   │
    │ getCell(...)     │
    └──────────────────┘
             ▲  (composition : Player possède un Board)
             │
    ┌──────────────────────────┐
    │         Player           │   (abstraite)
    ├──────────────────────────┤
    │ name                     │
    │ board                    │
    ├──────────────────────────┤
    │ placeShips() = 0         │
    │ getAttack()  = 0         │
    │ recordAttack(...) = 0    │
    │ hasLost()                │
    └──────────────────────────┘
          ▲                 ▲
          │    (heritage)   │    (Humanplayer et ai herite de Player)
 ┌─────────────────┐   ┌─────────────────┐
 │   HumanPlayer   │   │       ai        │
 ├─────────────────┤   ├─────────────────┤
 │ input clavier   │   │ attackGrid      │
 │ placeShips()    │   │ huntingCells    │
 │ getAttack()     │   │ hitCells        │
 │                 │   │ direction/hunt  │
 |                 |   | recordAttack()  |
 └─────────────────┘   └─────────────────┘

 ┌──────────────────────────────────┐
 │               Game               │
 ├──────────────────────────────────┤
 │ human    : Player*               │
 │ computer : Player*               │
 │ gameOver : bool                  │
 ├──────────────────────────────────┤
 │ play()                           │
 └──────────────────────────────────┘


┌──────────────────────────────────────────────────────────────────────────────┐
│ 3) FONCTIONS ESSENTIELLES (EXEMPLES)                                         │
└──────────────────────────────────────────────────────────────────────────────┘

a) Placement de navire
   - Vérifie limites, collisions, et interdiction de contact.

   bool Board::placeShip(int row, int col, int size, bool horizontal);

b) Attaque avec détection de “coulé”
   - Retourne hit/miss, et met shipSunk = true si navire entièrement touché.

   bool Board::attack(int row, int col, bool& shipSunk);

c) Affichage côte à côte
   - Calcule la longueur “visible” (sans ANSI) pour alignement correct.

   void printBoardsSideBySide(const Board& left, bool leftShowShips,const Board& right, bool rightShowShips);

d) IA : enregistrement du tir
   - Met à jour attackGrid + stratégie de chasse + reset si navire coulé.

   void ai::recordAttack(int row, int col, bool hit, bool shipSunk);

┌──────────────────────────────────────────────────────────────────────────────┐
│ 4) INTERFACE ET ILLUSTRATIONS (CONSOLE)                                      │
└──────────────────────────────────────────────────────────────────────────────┘
Le jeu affiche :
 • Un banner ASCII (logo / titre)
 • Deux plateaux affichés côte à côte :
    - Plateau du joueur (navires visibles)
    - Plateau ennemi (navires cachés : hits/miss visibles)
 • Une légende avec symboles

Légende :
  ~  : eau
  •  : tir raté (miss)
  X  : touché (hit)
  ■ / 🟥 : bateau détruit (destroyed)

Exemple d’illustration ASCII :

                   *              )               (     
 (        (      (  `          ( /(               )\ )  
 )\ )     )\     )\))(   (     )\()) (   (   (   (()/(  
(()/(  ((((_)(  ((_)()\  )\   ((_)\  )\  )\  )\   /(_)) 
 /(_))_ )\ _ )\ (_()((_)((_)    ((_)((_)((_)((_) (_))   
(_)) __|(_)_\(_)|  \/  || __|  / _ \\ \ / / | __|| _ \  
  | (_ | / _ \  | |\/| || _|  | (_) |\ V /  | _| |   /  
   \___|/_/)\_\ )_|  |_||___|  \___/  (_/   |__)||_|_\  


┌──────────────────────────────────────────────────────────────────────────────┐
│ 5) PROGRAMMATION GÉNÉRIQUE (TEMPLATES)                                       │
└──────────────────────────────────────────────────────────────────────────────┘
Dans cette version du projet, **les templates C++ ne sont pas utilisés**.

Justification :
- Le jeu manipule des entités spécifiques (grilles 10×10, joueurs humain/IA, états fixes).
- La programmation générique n’apporte pas de gain direct pour les fonctionnalités actuelles.
- L’utilisation de la STL (vector, pair, etc.) suffit pour les besoins du projet.

Ouverture :
- Les templates pourraient être ajoutés dans une version future pour **généraliser** certaines parties,
  par exemple : moteur de règles, types de joueurs supplémentaires, tailles de grilles
  configurables, ou variantes de modes de jeu.

  
┌──────────────────────────────────────────────────────────────────────────────┐
│ 6) UTILISATION DE L’IA (CHATGPT) DANS LE PROJET                              │
└──────────────────────────────────────────────────────────────────────────────┘
J’ai utilisé ChatGPT comme assistant de développement à environ 20%–30% pour :
 • Corriger des erreurs (compilation / linking)
 • Améliorer l’organisation (hpp / cpp, signatures override)
 • Générer / adapter des fonctions d’affichage (ASCII, couleurs, impression lente)
 • Déboguer la logique IA (gestion de shipSunk et reset hunting)
 • Proposer des améliorations de structure et de lisibilité

Le code final a été intégré, testé et ajusté manuellement.

┌──────────────────────────────────────────────────────────────────────────────┐
│ 7) CONCLUSION                                                                │
└──────────────────────────────────────────────────────────────────────────────┘
Ce projet met en œuvre :
 • Programmation orientée objet (héritage, abstraction, polymorphisme)
 • Jeu tour par tour avec conditions de victoire
 • IA simple mais efficace (random + hunting)
 • Affichage console avancé (ANSI, Unicode, alignement)
