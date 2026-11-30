#include "Entity.hpp"

Entity::Entity(int x, int y, char sym) : symbol(sym) {
    pos.x = x;
    pos.y = y;
}

void Entity::SetPosition(int x, int y) {
    pos.x = x;
    pos.y = y;
}

Position Entity::GetPosition() const {
    return pos;
}

char Entity::GetSymbol() const {
    return symbol;
}