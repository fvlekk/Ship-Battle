#ifndef AI_HPP
#define AI_HPP

#include "player.hpp"
#include <vector>
#include <utility>


class ai : public Player {
private:
    char attackGrid[10][10];
    std::vector<std::pair<int, int>> huntingCells;
    std::vector<std::pair<int, int>> hitCells;
    int direction; // 0 = pas de direction, 1 = horizontal, 2 = vertical
    bool hunting;

    void addAdjacentCells(int row, int col);
    void tryNextDirection();
    void clearHuntingState();

public:
    ai();
    bool placeShips() override;
    std::pair<int, int> getAttack() override;
    void recordAttack(int row, int col, bool hit, bool shipSunk = false) override;
    void computerwins();

};

#endif