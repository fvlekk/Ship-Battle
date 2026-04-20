#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "board.hpp"
#include <string>
#include <utility>
#include <thread>
#include <chrono>

class Player {
protected:
    std::string name;
    Board board;

public:
    Player(const std::string& playerName);
    virtual ~Player() = default;

    // Board access
    const Board& getBoard() const;
    Board& getBoard();

    // Player info
    std::string getName() const;

    
    virtual bool placeShips() = 0;
    virtual std::pair<int, int> getAttack() = 0;
    virtual void recordAttack(int row, int col, bool hit, bool shipSunk = false) = 0;

};

#endif