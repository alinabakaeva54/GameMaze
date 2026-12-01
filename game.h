#pragma once
#include <vector>
#include <string>
#include "grafic.h"

struct GameState {
    int currentLevel;
    std::vector<std::string> currentMap;
    int playerX;
    int playerY;
    int playerStartX;
    int playerStartY;
    std::vector<Griver> grivers;
    std::vector<bool> collectedMaps;
    bool isPlayerAlive;
    bool isNight;
    bool isLiana;
    int movesFromStart;
    bool grieverCanMove;  // гривер начинает двигаться только через 5 ходов
    bool gameWon;
    bool levelComplete;
};

void initGame();
void loadLevel(int level);
void update();
GameState& getGameState();
bool checkWin();
bool checkDeath();
void restartLevel();
void goToNextLevel();