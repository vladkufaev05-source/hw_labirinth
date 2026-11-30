#pragma once
#include "Position.hpp"

class Entity {
private:
    Position pos;
    char symbol;

protected:
    void SetPosition(int x, int y);

public:
    Entity(int x, int y, char sym);
    Position GetPosition() const;
    char GetSymbol() const;
};