#pragma once
#include "Entity.hpp"

class Player : public Entity {
private:
    int keys;
    int steps;

public:
    Player(int x, int y);
    void Move(int dx, int dy);
    void AddKey();
    bool SpendKey();
    int GetKeys() const;
    int GetSteps() const;
    void IncrementSteps();
};