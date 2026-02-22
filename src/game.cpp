#include "game.hpp"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>


Game::Game() {
    // Initialization
    InitWindow(screenWidth, screenHeight, "Match 3 Game");
    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second

    // Initialize grid with random tile types
    srand(time(NULL));
    randGrid();
}

Game::~Game() {
    // De-Initialization
    CloseWindow();        // Close window and OpenGL context
}

void Game::run() {
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        if (state == UPDATE) {
            // Update game logic here
            if (checkMatch()) {
                removeMatches();
            }
            state = FALLING;
        } else if (state == FALLING) {
            WaitTime(0.2f);
            tileFall();
            if (removed==0) {
                combo++;
                combo = fmin(combo, 8);
                if (checkMatch()) removeMatches();
                if (removed==0) {
                    state = IDLE;
                    combo = 0;
                }
            }
        } else if (state == SWAPPING) {
            // Swapping state logic here
        } else if (state == IDLE) {
            // Idle state logic here
            getMouseOperation();
        } else {
            // Handle other states if needed
            printf("Unknown game state: %d\n", state);
        }

        drawGrid();
        drawInfo();

        EndDrawing();
    }    
}

void Game::randGrid() {
    for (int y = 0; y < gridHeight; y++) {
        for (int x = 0; x < gridWidth; x++) {
            tiles[x][y] = rand() % numTileTypes;
        }
    }
}

void Game::drawGrid() {
    for (int y = 0; y < gridHeight; y++) {
        for (int x = 0; x < gridWidth; x++) {
            DrawRectangle(offsetX + x * tileSize, offsetY + y * tileSize, tileSize, tileSize, gridColor);
            Rectangle rect = { static_cast<float>(offsetX + x * tileSize), static_cast<float>(offsetY + y * tileSize), static_cast<float>(tileSize), static_cast<float>(tileSize) };
            if (matches[x][y]) {
                DrawRectangleLinesEx(rect, borderMatchThickness, tileMatchColor);
            } else {
                DrawRectangleLinesEx(rect, borderThickness, tileColor);
            }
            if (tiles[x][y] >= 0) {
                const char* tile = TextFormat("%c", tileChars[tiles[x][y]]);
                DrawText(tile, offsetX + x * tileSize + tileSize / 4, offsetY + y * tileSize + tileSize / 4, tileSize / 2, tileColors[tiles[x][y]]);
            }
        }
    }

    if (selectedTile.x != -1 && selectedTile.y != -1) {
        Rectangle rect = { static_cast<float>(offsetX + selectedTile.x * tileSize), static_cast<float>(offsetY + selectedTile.y * tileSize), static_cast<float>(tileSize), static_cast<float>(tileSize) };
        DrawRectangleLinesEx(rect, borderThickness, RED);
    }
}

bool Game::checkMatch() {
    // Check horizontally if 3 tiles of the same type are adjacent
    // mark these 3 tiles in the matches array
    bool ret = false;
    for (int y = 0; y < gridHeight; y++) {
        for (int x = 0; x < gridWidth - 2; x++) {
            if (tiles[x][y] == tiles[x + 1][y] && tiles[x][y] == tiles[x + 2][y]) {
                matches[x][y] = true;
                matches[x + 1][y] = true;
                matches[x + 2][y] = true;
                ret = true;
            }
        }
    }
    // Check vertically if 3 tiles of the same type are adjacent
    // mark these 3 tiles in the matches array
    for (int x = 0; x < gridWidth; x++) {
        for (int y = 0; y < gridHeight - 2; y++) {
            if (tiles[x][y] == tiles[x][y + 1] && tiles[x][y] == tiles[x][y + 2]) {
                matches[x][y] = true;
                matches[x][y + 1] = true;
                matches[x][y + 2] = true;
                ret = true;
            }
        }
    }
    return ret;
}

void Game::removeMatches() {
    removed = 0;
    // Remove matched tiles and shift down the above tiles
    for (int y = gridHeight - 1; y >= 0; y--) {
        for (int x = 0; x < gridWidth; x++) {
            if (matches[x][y]) {
                if (tiles[x][y] >= 0) {
                    removed++;
                }
                tiles[x][y] = -1; // Mark as empty
                matches[x][y] = false; // Clear match mark
            }
        }
    }
    if (removed > 0) {
        score += removed * 10 * (1 + combo);
    }
}

void Game::tileFall() {
    // From bottom to top, if a tile is empty, shift down the above tiles
    // if the top tile is empty, generate a new random tile
    // return the number of tiles removed in this fall
    int newRemoved = 0;
    
    for (int y = gridHeight - 1; y >= 0; y--) {
        for (int x = 0; x < gridWidth; x++) {
            if (tiles[x][y] == -1) {
                if (y==0) {
                    tiles[x][y] = rand() % numTileTypes; // New random tile at the top
                } else {
                    newRemoved++;
                    tiles[x][y] = tiles[x][y - 1]; // Shift down
                    tiles[x][y - 1] = -1; // Mark as empty
                }
            }
        }
    }
    removed = newRemoved;
}

void Game::getMouseOperation() {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        int mouseX = GetMouseX();
        int mouseY = GetMouseY();
        int tileX = (mouseX - offsetX) / tileSize;
        int tileY = (mouseY - offsetY) / tileSize;
        if (tileX >= 0 && tileX < gridWidth && tileY >= 0 && tileY < gridHeight) {
            if (selectedTile.x == -1 && selectedTile.y == -1) {
                selectedTile.x = tileX;
                selectedTile.y = tileY;
            } else if (isAdjacent(selectedTile.x, selectedTile.y, tileX, tileY)) {
                // Swap tiles
                int temp = tiles[(int)selectedTile.x][(int)selectedTile.y];
                tiles[(int)selectedTile.x][(int)selectedTile.y] = tiles[tileX][tileY];
                tiles[tileX][tileY] = temp;

                if (checkMatch()) {
                    state = UPDATE; // After swapping, check for matches
                } else {
                    // Swap back if no match
                    temp = tiles[(int)selectedTile.x][(int)selectedTile.y];
                    tiles[(int)selectedTile.x][(int)selectedTile.y] = tiles[tileX][tileY];
                    tiles[tileX][tileY] = temp;
                }
                selectedTile.x = -1;
                selectedTile.y = -1;
            } else {
                selectedTile.x = tileX;
                selectedTile.y = tileY;
            }
        }
    }
}

void Game::drawInfo() {
    //DrawText(TextFormat("FPS: %d Removed %d", GetFPS(), removed), 10, 10, 20, DARKGRAY);
    //DrawText(TextFormat("Pos: %d, %d", GetMouseX(), GetMouseY()), 10, 40, 20, DARKGRAY);
    DrawText(TextFormat("Score: %d", score), 10, 10, 20, ORANGE);
    if (combo > 1) {
        DrawText(TextFormat("Combo: x%d", combo), 10, 40, 20, ORANGE);
    }
}

bool Game::isAdjacent(int x1, int y1, int x2, int y2) {
    return (abs(x1 - x2) + abs(y1 - y2) == 1);
}