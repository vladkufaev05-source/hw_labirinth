#pragma once
#include "Maze.hpp"
#include "Player.hpp"
#include "Door.hpp"
#include <string>

enum class GameStatus {
    RUNNING,
    WON,
    QUIT
};

class Game {
private:
    Maze maze;
    Player player;
    Door door;
    GameStatus status;

    void PrintMap() const;
    void PrintState() const;
    void PrintEvent(const std::string& event) const;

public:
    Game();
    void Run();
};