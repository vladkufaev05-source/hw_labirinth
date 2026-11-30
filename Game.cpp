#include "Game.hpp"
#include <iostream>

Game::Game() : player(1, 1), door(5, 3), status(GameStatus::RUNNING) {}

void Game::PrintMap() const {
    Position pPos = player.GetPosition();
    Position dPos = door.GetPosition();
    
    for (int y = 0; y < 7; ++y) {
        for (int x = 0; x < 11; ++x) {
            if (pPos.x == x && pPos.y == y) {
                std::cout << 'P';
            } else if (!door.IsOpen() && dPos.x == x && dPos.y == y) {
                std::cout << 'D';
            } else {
                std::cout << maze.GetCell(x, y);
            }
        }
        std::cout << '\n';
    }
}

void Game::PrintState() const {
    std::cout << "MAP\n";
    PrintMap();
    std::cout << "KEYS " << player.GetKeys() << "\n";
    std::cout << "STEPS " << player.GetSteps() << "\n";
    
    std::string statusStr;
    if (status == GameStatus::RUNNING) statusStr = "RUNNING";
    else if (status == GameStatus::WON) statusStr = "WON";
    else statusStr = "QUIT";
    
    std::cout << "STATUS " << statusStr << "\n";
}

void Game::PrintEvent(const std::string& event) const {
    std::cout << event << "\n";
}

void Game::Run() {
    std::cout << "MAZE_ESCAPE\n";
    PrintState();
    std::cout << "COMMAND\n";

    std::string cmd;
    while (std::getline(std::cin, cmd)) {
        if (!cmd.empty() && cmd.back() == '\r') {
            cmd.pop_back();
        }

        if (cmd.length() != 1) {
            PrintEvent("EVENT INVALID_COMMAND");
            PrintState();
        } else {
            char c = cmd[0];
            if (c == 'Q' || c == 'q') {
                status = GameStatus::QUIT;
                PrintEvent("EVENT QUIT");
                PrintState();
                return;
            }

            int dx = 0, dy = 0;
            bool isValidMoveCmd = true;

            if (c == 'W' || c == 'w') dy = -1;
            else if (c == 'S' || c == 's') dy = 1;
            else if (c == 'A' || c == 'a') dx = -1;
            else if (c == 'D' || c == 'd') dx = 1;
            else isValidMoveCmd = false;

            if (!isValidMoveCmd) {
                PrintEvent("EVENT INVALID_COMMAND");
                PrintState();
            } else {
                int newX = player.GetPosition().x + dx;
                int newY = player.GetPosition().y + dy;

                if (!maze.IsInBounds(newX, newY)) {
                    PrintEvent("EVENT BLOCKED");
                    PrintState();
                } else {
                    char targetCell = maze.GetCell(newX, newY);

                    if (targetCell == '#') {
                        PrintEvent("EVENT BLOCKED");
                        PrintState();
                    } else if (!door.IsOpen() && door.GetPosition().x == newX && door.GetPosition().y == newY) {
                        if (door.TryOpen(player)) {
                            player.Move(dx, dy);
                            player.IncrementSteps();
                            PrintEvent("EVENT DOOR_OPENED");
                            PrintState();
                        } else {
                            PrintEvent("EVENT LOCKED");
                            PrintState();
                        }
                    } else {
                        player.Move(dx, dy);
                        player.IncrementSteps();

                        if (targetCell == 'K') {
                            player.AddKey();
                            maze.RemoveKey(newX, newY);
                            PrintEvent("EVENT KEY_COLLECTED");
                            PrintState();
                        } else if (targetCell == 'E') {
                            status = GameStatus::WON;
                            PrintEvent("EVENT WON");
                            PrintState();
                            return;
                        } else {
                            PrintEvent("EVENT MOVED");
                            PrintState();
                        }
                    }
                }
            }
        }

        if (status == GameStatus::RUNNING) {
            std::cout << "COMMAND\n";
        } else {
            break;
        }
    }

    if (status == GameStatus::RUNNING) {
        status = GameStatus::QUIT;
        PrintEvent("EVENT INPUT_END");
        PrintState();
    }
}