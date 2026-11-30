- Компилятор: GCC (g++) или Clang (clang++)
- Стандарт: C++17

Команда сборки и запуска
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Entity.cpp Player.cpp Door.cpp Maze.cpp Game.cpp -o maze_escape
./maze_escape
