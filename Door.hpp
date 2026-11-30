#pragma once
#include "Entity.hpp"

class Player;

class Door : public Entity {
private:
    bool is_open;

public:
    Door(int x, int y);
    bool IsOpen() const;
    void Open();
    bool TryOpen(Player& player);
};