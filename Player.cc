#include "Player.h"
Player::Player(bool white): white{white} {}

Player::~Player() {}

bool Player::getColour() const {
    return white;
}
