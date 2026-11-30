#include "Player.hpp"

Player::Player(int x, int y) : Entity(x, y, 'P'), keys(0), steps(0) {}

void Player::Move(int dx, int dy) {
    Position current = GetPosition();
    SetPosition(current.x + dx, current.y + dy);
}

void Player::AddKey() {
    keys++;
}

bool Player::SpendKey() {
    if (keys > 0) {
        keys--;
        return true;
    }
    return false;
}

int Player::GetKeys() const {
    return keys;
}

int Player::GetSteps() const {
    return steps;
}

void Player::IncrementSteps() {
    steps++;
}