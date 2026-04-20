#include "include/game.hpp"
#include "include/board.hpp"

#include <iostream>
#include <limits>

int main() {

    system("clear || cls");
    printShip(200);
    Game game;
    game.play();

    char playAgain;
    while (true) {
        std::cout << "\nPlay again? (y/n): ";
        if (!(std::cin >> playAgain)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');//supprimer l'entree invalide du buffer
            continue;
        }
        if (playAgain == 'y' || playAgain == 'Y') {
            return main();
        }
        if (playAgain == 'n' || playAgain == 'N') {
            break;
        }
        std::cout << "Please enter 'y' or 'n'.\n";
    }

    std::cout << "Thanks for playing!" << std::endl;
    return 0;
}
