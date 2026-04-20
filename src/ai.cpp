#include "../include/ai.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

ai::ai() : Player("Computer"), direction(0), hunting(false) {// constructeur de l'ia
    srand(time(0));
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {//
            attackGrid[i][j] = '.';
        }
    }
}

void ai::addAdjacentCells(int row, int col) {
    // haut
    if (row - 1 >= 0 && attackGrid[row - 1][col] == '.') {// si valide et non attaquee
        huntingCells.push_back({row - 1, col});
    }
    // bas
    if (row + 1 < 10 && attackGrid[row + 1][col] == '.') {
        huntingCells.push_back({row + 1, col});
    }
    // gauche
    if (col - 1 >= 0 && attackGrid[row][col - 1] == '.') {
        huntingCells.push_back({row, col - 1});
    }
    // droite
    if (col + 1 < 10 && attackGrid[row][col + 1] == '.') {
        huntingCells.push_back({row, col + 1});
    }
}

void ai::tryNextDirection() {// essayer la prochaine direction lors d'une chasse
    if (hitCells.empty()) return;

    // recommencer la chasse a partir du premier hit
    int row = hitCells[0].first;
    int col = hitCells[0].second;

    if (direction == 1) { // Horizontal
        if (col > 0 && attackGrid[row][col-1] == '.') {// si a gauche est valide et non attaquee
            huntingCells.push_back({row, col-1});
        }
        if (col < 9 && attackGrid[row][col+1] == '.') {
            huntingCells.push_back({row, col+1});
        }
    } else if (direction == 2) { // Vertical
        if (row > 0 && attackGrid[row-1][col] == '.') {// si au dessus est valide et non attaquee
            huntingCells.push_back({row-1, col});
        }
        if (row < 9 && attackGrid[row+1][col] == '.') {
            huntingCells.push_back({row+1, col});
        }
    }
}

void ai::clearHuntingState() {
    huntingCells.clear();
    hitCells.clear();
    direction = 0;
    hunting = false;
}

bool ai::placeShips() {// placer les bateaux de l'ia
    int ships[] = {5, 4, 3, 3, 2};
    for (int size : ships) {// pour chaque bateau
        while (true) {
            int row = rand() % 10;
            int col = rand() % 10;
            bool horizontal = rand() % 2;
            if (board.placeShip(row, col, size, horizontal)) {
                break;
            }
        }
    }
    return true;
}

pair<int, int> ai::getAttack() {// obtenir la prochaine attaque de l'ia

    // si il y a des cellules a chasser
    if (!huntingCells.empty()) {
        auto target = huntingCells.back();
        huntingCells.pop_back();
        return target;
    }

    // sinon attack random 
    while (true) {
        int row = rand() % 10;
        int col = rand() % 10;
        if (attackGrid[row][col] == '.') {
            return {row, col};
        }
    }
}

void ai::recordAttack(int row, int col, bool hit, bool shipSunk) {// enregistrer le resultat de l'attaque
    if (hit) {
        attackGrid[row][col] = 'H';
        hitCells.push_back({row, col});
        hunting = true;

        if (hitCells.size() == 1) {// premier hit
            addAdjacentCells(row, col);// ajouter les cellules adjacentes a la liste des cellules a chasser
        } else {
            if (direction == 0) {// determiner la direction
                if (row == hitCells[0].first) direction = 1;// horizontal
                else if (col == hitCells[0].second) direction = 2; // vertical
            }

            if (direction == 1) { // horizontal
                if (col > hitCells[0].second) {
                    if (col + 1 < 10 && attackGrid[row][col + 1] == '.') huntingCells.push_back({row, col + 1});
                    else tryNextDirection();
                } else {
                    if (col - 1 >= 0 && attackGrid[row][col - 1] == '.') huntingCells.push_back({row, col - 1});
                    else tryNextDirection();// essayer la prochaine direction
                }
            } else if (direction == 2) { // vertical
                if (row > hitCells[0].first) {// vers le bas
                    if (row + 1 < 10 && attackGrid[row + 1][col] == '.') huntingCells.push_back({row + 1, col});// ajouter la cellule en bas
                    else tryNextDirection();
                } else {
                    if (row - 1 >= 0 && attackGrid[row - 1][col] == '.') huntingCells.push_back({row - 1, col});
                    else tryNextDirection();
                }
            }
        }

        // si le bateau est coule reinitialiser l'etat de chasse
        if (shipSunk) clearHuntingState();

    } else {
        attackGrid[row][col] = 'M';
        if (hunting) tryNextDirection();
    }
}

void ai::computerwins( ) {
    system("clear || cls");
    std::cout << "\033[31m";

    const char* lines[] = {
R"(                             *              )               (                    )",
R"(           (        (      (  `          ( /(               )\ )                 )",
R"(           )\ )     )\     )\))(   (     )\()) (   (   (   (()/(                 )",
R"(          (()/(  ((((_)(  ((_)()\  )\   ((_)\  )\  )\  )\   /(_))                )",
R"(           /(_))_ )\ _ )\ (_()((_)((_)    ((_)((_)((_)((_) (_))                  )",
R"(          (_)) __|(_)_\(_)|  \/  || __|  / _ \\ \ / / | __|| _ \                 )",
R"(            | (_ | / _ \  | |\/| || _|  | (_) |\ V /  | _| |   /                 )",
R"(             \___|/_/ \_\ |_|  |_||___|  \___/  \_/   |___||_|_\                 )",
R"(          )     *     (                       (                (        )  (     )",
R"(   (   ( /(   (  `    )\ )         *   )      )\ )   (  (      )\ )  ( /(  )\ )  )",
R"(   )\  )\())  )\))(  (()/(    (  ` )  /( (   (()/(   )\))(   '(()/(  )\())(()/(  )",
R"( (((_)((_)\  ((_)()\  /(_))   )\  ( )(_)))\   /(_)) ((_)()\ )  /(_))((_)\  /(_)) )",
R"( )\___  ((_) (_()((_)(_))  _ ((_)(_(_())((_) (_))   _(())\_)()(_))   _((_)(_))   )",
R"(((/ __|/ _ \ |  \/  || _ \| | | ||_   _|| __|| _ \  \ \((_)/ /|_ _| | \| |/ __|  )",
R"( | (__| (_) || |\/| ||  _/| |_| |  | |  | _| |   /   \ \/\/ /  | |  | .` |\__ \  )",
R"(  \___|\___/ |_|  |_||_|   \___/   |_|  |___||_|_\    \_/\_/  |___| |_|\_||___/  )",
R"(                                                                                  )"
    };

    for (const char* line : lines) {
        std::cout << line << '\n' << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    std::cout << "\033[0m" << std::flush;
}
