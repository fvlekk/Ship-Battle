#include "../include/game.hpp"
#include "../include/board.hpp"
#include <iostream>
using namespace std;

Game::Game() : human(new HumanPlayer("Player")), computer(new ai()), gameOver(false) {}

Game::~Game() {
    delete human;
    delete computer;
}


// Affichage des deux plateaux cote a cote
static void drawBoards(Player* human, Player* computer) {
    printBoardsSideBySide(human->getBoard(), true,computer->getBoard(), false);
}


void Game::play() {
    system("clear || cls");

    // Place ships
    human->placeShips();
    system("clear || cls");
    computer->placeShips();

    while (!gameOver) {
        system("clear || cls");
        printLogoPadded(25);
        drawBoards(human, computer);

        // -------------------------
        // Player's turn
        // -------------------------
        cout << "\nYOUR TURN\n";

        bool playerHit = false;
        bool validAttack = false;

        while (!validAttack) {
            auto [row, col] = human->getAttack();
            bool shipSunk = false;

            // si celle deja attaquee, choisir une autre
            char cell = computer->getBoard().getCell(row, col);
            if (cell == 'H' || cell == 'M' || cell == 'D') {
                cout << "You've already attacked (" << row << ", " << col << "). Choose another cell.\n";
                continue;
            }

            validAttack = true;
            playerHit = computer->getBoard().attack(row, col, shipSunk);

            system("clear || cls");
            printLogoPadded(25);
            drawBoards(human, computer);

            if (playerHit) {
                cout << "\n💥 HIT at " << row << ", " << col << "!\n";
                if (shipSunk) cout << "☠ You sunk a ship!\n";
                cout << "You get another attack!\n";
            } else {
                cout << "\n🌊 MISS at " << row << ", " << col << "!\n";
            }

            if (!computer->getBoard().hasShipsLeft()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(800));
                human->humanwins();
                gameOver = true;
                break;
            }
        }

        if (gameOver) break;

        // attaques supplementaires si touche
        while (playerHit && !gameOver) {
            auto [row, col] = human->getAttack();
            bool shipSunk = false;

            char cell = computer->getBoard().getCell(row, col);
            if (cell == 'H' || cell == 'M' || cell == 'D') {
                cout << "You've already attacked (" << row << ", " << col << "). Choose another cell.\n";
                continue;
            }

            playerHit = computer->getBoard().attack(row, col, shipSunk);

            system("clear || cls");
            printLogoPadded(25);
            drawBoards(human, computer);

            if (playerHit) {
                cout << "\n💥 HIT at " << row << ", " << col << "!\n";
                if (shipSunk) cout << "☠ You sunk a ship!\n";
                cout << "You get another attack!\n";
            } else {
                cout << "\n🌊 MISS at " << row << ", " << col << "!\n";
            }

            if (!computer->getBoard().hasShipsLeft()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(800));
                human->humanwins();
                gameOver = true;
                break;
            }
        }

        if (gameOver) break;

        // -------------------------
        // Computer's turn
        // -------------------------
        cout << "\nCOMPUTER'S TURN\n";
        bool computerHit = false;

        do {
            auto [row, col] = computer->getAttack();
            bool shipSunk = false;

            // si celle deja attaquee, choisir une autre
            char cell = human->getBoard().getCell(row, col);
            if (cell == 'H' || cell == 'M' || cell == 'D') {
                continue;
            }

            computerHit = human->getBoard().attack(row, col, shipSunk);
            computer->recordAttack(row, col, computerHit, shipSunk);


            system("clear || cls");
            printLogoPadded(25);
            drawBoards(human, computer);

            if (computerHit) {
                cout << "\n💥 Computer HIT at " << row << ", " << col << "!\n";
                if (shipSunk) cout << "☠ Computer sunk one of your ships!\n";
                cout << "Computer gets another attack!\n";
            } else {
                cout << "\n🌊 Computer MISS at " << row << ", " << col << "!\n";
            }

            if (!human->getBoard().hasShipsLeft()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(800));
                computer->computerwins();
                gameOver = true;
                break;
            }

        } while (computerHit && !gameOver);
    }
}
