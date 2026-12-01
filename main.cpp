#include "game.h"
#include "grafic.h"
#include <iostream>

int main() {
    initGrafic();
    initGame();
    
    while (isWindowOpen()) {
        GameState& state = getGameState();
        
        if (state.gameWon) {
            drawWinScreen();
            if (IsKeyPressed(KEY_R)) {
                initGame();
            }
        } else if (!state.isPlayerAlive) {
            std::string reason = state.isLiana ? "Caught by vines!" : "Caught by Griever!";
            drawDeathScreen(reason);
            if (IsKeyPressed(KEY_R)) {
                restartLevel();
            }
        } else {
            // Проверяем доступ к 4 уровню
            if (state.currentLevel == 4 && !hasAllMaps()) {
                drawLockedSector(state.collectedMaps);
                if (IsKeyPressed(KEY_ESCAPE)) {
                    state.currentLevel = 1;
                    loadLevel(1);
                }
            } else {
                update();
                
                drawMap(
                    state.currentMap,
                    state.playerX,
                    state.playerY,
                    state.isPlayerAlive,
                    state.isNight,
                    state.isLiana,
                    state.grivers,
                    state.currentLevel,
                    state.collectedMaps
                );
            }
        }
        
        delayFrame();
    }
    
    cleanGrafic();
    return 0;
}