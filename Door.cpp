#include "Door.hpp"
#include "Player.hpp"

Door::Door(int x, int y) : Entity(x, y, 'D'), is_open(false) {}

bool Door::IsOpen() const {
    return is_open;
}

void Door::Open() {
    is_open = true;
}

bool Door::TryOpen(Player& player) {
    if (is_open) {
        return true;
    }
    if (player.SpendKey()) {
        Open();
        return true;
    }
    return false;
}