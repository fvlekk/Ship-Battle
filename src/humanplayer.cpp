#include "../include/humanplayer.hpp"
#include "../include/board.hpp"
#include <iostream>
#include <limits>
using namespace std;

HumanPlayer::HumanPlayer(const std::string& name) : Player(name) {}

bool HumanPlayer::placeShips() {
    int ships[] = {5, 4, 3, 3, 2};
    string shipNames[] = {"Carrier", "Battleship", "Cruiser", "Submarine", "Destroyer"};

    

    for (int i = 0; i < 5; i++) {
        printLogo();
        cout << "\n             == Place your ship ==" << endl;
        board.print(true);
        while (true) {
            cout << "\nPlace " << shipNames[i] << " (size " << ships[i] << "): ";
            cout << "Enter row, column, and direction (h/v): ";
            int row, col;
            char dir;
            if (!(cin >> row >> col >> dir)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Please enter: <row> <col> <h/v> (e.g., 3 4 h).\n";
                continue;
            }

            if (row < 0 || row >= Board::SIZE || col < 0 || col >= Board::SIZE) {
                cout << "Coordinates out of bounds! Try again (0-9).\n";
                continue;
            }
            if (dir != 'h' && dir != 'H' && dir != 'v' && dir != 'V') {
                cout << "Invalid direction! Use h or v.\n";
                continue;
            }
            bool horizontal = (dir == 'h' || dir == 'H');
            if (board.placeShip(row, col, ships[i], horizontal)) {
                break;
            }
            cout << "Invalid placement! Try again.\n";
        }
        system("clear || cls");
    }
    return true;
}

pair<int, int> HumanPlayer::getAttack() {
    int row, col;
    while (true) {
        cout << "Enter attack coordinates (row col): ";
        if (!(cin >> row >> col)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter two numbers (e.g., 3 4).\n";
            continue;
        }

        if (row < 0 || row >= Board::SIZE || col < 0 || col >= Board::SIZE) {
            cout << "Coordinates out of bounds! Try again (0-9).\n";
            continue;
        }

        return {row, col};
    }
}
void HumanPlayer::recordAttack(int row, int col, bool hit, bool shipSunk){
    // le joueur humain n'a pas besoin d'enregistrer les attaques
}
void HumanPlayer::humanwins() {
    system("clear || cls");
    std::cout << "\033[32m"; // green

    const char* lines[] = {
R"(                   *              )               (     )",
R"( (        (      (  `          ( /(               )\ )  )",
R"( )\ )     )\     )\))(   (     )\()) (   (   (   (()/(  )",
R"((()/(  ((((_)(  ((_)()\  )\   ((_)\  )\  )\  )\   /(_)) )",
R"( /(_))_ )\ _ )\ (_()((_)((_)    ((_)((_)((_)((_) (_))   )",
R"((_)) __|(_)_\(_)|  \/  || __|  / _ \\ \ / / | __|| _ \  )",
R"(  | (_ | / _ \  | |\/| || _|  | (_) |\ V /  | _| |   /  )",
R"(   \___|/_/)\_\ )_|  |_||___|  \___/  (_/   |__)||_|_\  )",
R"(        ( /( ( /(           (  (      )\ )  ( /(        )",
R"(        )\()))\())     (    )\))(   '(()/(  )\())       )",
R"(       ((_)\((_)\      )\  ((_)()\ )  /(_))((_)\        )",
R"(      __ ((_) ((_)  _ ((_) _(())\_)()(_))   _((_)       )",
R"(      \ \ / // _ \ | | | | \ \((_)/ /|_ _| | \| |       )",
R"(       \ V /| (_) || |_| |  \ \/\/ /  | |  | .` |       )",
R"(        |_|  \___/  \___/    \_/\_/  |___| |_|\_|       )"
    };

    for (const char* line : lines) {
        std::cout << line << '\n' << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    std::cout << "\033[0m" << std::flush; // reset
}
