#ifndef GAME_HPP
#define GAME_HPP

#include "humanplayer.hpp"
#include "board.hpp"
#include "ai.hpp"

class Game {
private:
    HumanPlayer* human;
    ai* computer;
    bool gameOver;

public:
    Game();
    ~Game();
    void play();

};

#endif
