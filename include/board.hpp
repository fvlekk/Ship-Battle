#ifndef BOARD_HPP
#define BOARD_HPP

#include <vector>
#include <string>
#include <ostream>


class Board {
public:
    static const int SIZE = 10;

    Board();

    bool placeShip(int row, int col, int size, bool horizontal);
    bool attack(int row, int col, bool& shipSunk);

    void print(bool showShips) const;          //affichage du plateau seul
    bool hasShipsLeft() const;
    char getCell(int row, int col) const;

private:
    char grid[SIZE][SIZE];

    bool isValidPosition(int row, int col) const;

    // fonction aide pour detecter si un bateau est coule
    void findShipCells(int row, int col, std::vector<std::pair<int, int>>& shipCells);
    bool isShipSunk(const std::vector<std::pair<int, int>>& shipCells) const;

    // fonction aide pour placement de bateau
    bool isNearShip(int r, int c) const;
};

// affichage cote a cote de deux plateaux
void printBoardsSideBySide(const Board& left, bool leftShowShips,const Board& right, bool rightShowShips);
void printShip(int msPerLine ) ;
void printLogo();            
void printLogo(std::ostream& out);      // utiliser pour les padding  (bien centrer le logo)

// utiliser pour le padding du logo
void printWithLeftPadding(const std::string& text, int spaces);
void printLogoPadded(int spaces);
#endif
