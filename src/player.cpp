#include "../include/player.hpp"
using namespace std;

Player::Player(const string& playerName) : name(playerName) {}

const Board& Player::getBoard() const {
    return board;
}

Board& Player::getBoard() {
    return board;
}

std::string Player::getName() const {
    return name;
}

