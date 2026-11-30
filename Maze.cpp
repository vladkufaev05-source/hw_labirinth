#include "Maze.hpp"

Maze::Maze() {
    const char* initialMap[] = {
        "###########",
        "#P..#....E#",
        "#.#.#.###.#",
        "#.#..D....#",
        "#.###.###.#",
        "#K....#...#",
        "###########"
    };
    
    for (int y = 0; y < 7; ++y) {
        for (int x = 0; x < 11; ++x) {
            char c = initialMap[y][x];
            if (c == 'P' || c == 'D') {
                cells[y][x] = '.';
            } else {
                cells[y][x] = c;
            }
        }
        cells[y][11] = '\0'; 
    }
}

bool Maze::IsInBounds(int x, int y) const {
    return (x >= 0 && x < 11 && y >= 0 && y < 7);
}

char Maze::GetCell(int x, int y) const {
    return cells[y][x];
}

void Maze::RemoveKey(int x, int y) {
    if (IsInBounds(x, y) && cells[y][x] == 'K') {
        cells[y][x] = '.';
    }
}