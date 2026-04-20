#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H

#include "player.hpp"

class HumanPlayer : public Player {
public:
    HumanPlayer(const std::string& name);
    bool placeShips() override;
    std::pair<int, int> getAttack() override;
    void recordAttack(int row, int col, bool hit, bool shipSunk = false) override;
    void humanwins();
};

#endif
