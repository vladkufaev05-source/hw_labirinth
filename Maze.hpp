#pragma once

class Maze {
private:
    char cells[7][12];
public:
    Maze();
    bool IsInBounds(int x, int y) const;
    char GetCell(int x, int y) const;
    void RemoveKey(int x, int y);
};