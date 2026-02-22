#ifndef __GAME_HPP__
#define __GAME_HPP__
#include "raylib.h"

class Game {
public:
    Game();
    ~Game();

    void run();

private:
    const int screenWidth = 800;
    const int screenHeight = 450;
    static const int gridWidth = 10;
    static const int gridHeight = 8;
    const int tileSize = 40;
    const Color gridColor = LIGHTGRAY;
    const Color tileColor = GRAY;
    const Color tileMatchColor = GOLD;
    const int borderThickness = 3;
    const int borderMatchThickness = 3;
    const int numTileTypes = 5;
    const Color tileColors[5] = { RED, GREEN, BLUE, YELLOW, PURPLE };
    const char tileChars[5] = { '@', '#', '$', '%', '&' };

    enum GameState {
        UPDATE,
        FALLING,
        IDLE,
        SWAPPING,
        MAX_STATE
    };
    GameState state = UPDATE;
    int offsetX = (screenWidth - gridWidth * tileSize) / 2;
    int offsetY = (screenHeight - gridHeight * tileSize) / 2;
    int tiles[gridWidth][gridHeight] = {0};
    bool matches[gridWidth][gridHeight] = {false};
    int removed = 0;
    int combo = 0;
    int score = 0;
    Vector2 selectedTile = { -1, -1 };

    void randGrid();
    void drawGrid();
    void updateGrid(int x, int y);
    bool checkMatch();
    void removeMatches();
    void tileFall();
    void drawInfo();
    bool isAdjacent(int x1, int y1, int x2, int y2);
    void getMouseOperation();
};

#endif // __GAME_HPP__