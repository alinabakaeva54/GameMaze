#include "grafic.h"
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <ctime>
#include "architecture.h"

using namespace std;

bool slidePlayer(const vector<string>& map, int& px, int& py, char dir) {
    int dx = 0, dy = 0;
    if (dir == 'W') dy = -1;
    if (dir == 'S') dy = 1;
    if (dir == 'A') dx = -1;
    if (dir == 'D') dx = 1;

    int currX = px;
    int currY = py;
    bool moved = false;

    while (true) {
        int nextX = currX + dx;
        int nextY = currY + dy;

        if (nextY < 0 || nextY >= map.size() || nextX < 0 || nextX >= map[nextY].size()) break;

        char cell = map[nextY][nextX];

        if (cell == '#') break;

        if (cell == 'L') {
            currX = nextX;
            currY = nextY;
            moved = true;
            break;
        }

        currX = nextX;
        currY = nextY;
        moved = true;
    }

    if (moved) {
        px = currX;
        py = currY;
    }
    return moved;
}

void moveGrivers(const vector<string>& map, vector<Griver>& grivers, int playerX, int playerY) {
    for (auto& g : grivers) {
        auto canMoveTo = [&](int x, int y) {
            if (y < 0 || y >= (int)map.size()) return false;
            if (x < 0 || x >= (int)map[y].size()) return false;
            return map[y][x] != '#';
            };

        if (g.x != playerX) {
            int dx = (playerX > g.x) ? 1 : -1;
            if (canMoveTo(g.x + dx, g.y)) {
                g.x += dx;
            }
        }
        else if (g.y != playerY) {
            int dy = (playerY > g.y) ? 1 : -1;
            if (canMoveTo(g.x, g.y + dy)) {
                g.y += dy;
            }
        }
    }
}

void checkItems(vector<string>& map, int px, int py, vector<bool>& collectedMaps, int level) {
    if (py >= 0 && py < map.size() && px >= 0 && px < map[py].size()) {
        if (map[py][px] == 'M') {
            map[py][px] = ' ';
            if (level <= 3) {
                collectedMaps[level - 1] = true;
            }
        }
    }
}

bool checkLianaDeath(const vector<string>& map, int px, int py) {
    if (py >= 0 && py < map.size() && px >= 0 && px < map[py].size()) {
        return map[py][px] == 'L';
    }
    return false;
}

int main() {
    initGrafic(900, 700);

    int currentLevel = 0;
    vector<bool> collectedMaps = { false, false, false };
    int playerX = 0, playerY = 0;
    bool isPlayerAlive = true;
    bool isLiana = false;
    bool isNight = false;
    bool levelTriggered = false;

    int moveCounter = 0;
    vector<Griver> grivers;
    float griverStepTimer = 0.0f;
    const float GRIVER_STEP_INTERVAL = 0.45f;

    vector<LevelData> levels = getLevels();
    vector<string> currentMap;

    auto resetLevel = [&]() {
        const auto& lvl = levels[currentLevel];
        currentMap = lvl.map;
        playerX = lvl.startX;
        playerY = lvl.startY;
        isPlayerAlive = true;
        isLiana = false;
        grivers.clear();
        moveCounter = 0;
        griverStepTimer = 0.0f;

        if (lvl.night.spawnAtPlayerStart) {
            isNight = true;
            levelTriggered = true;
            for (int i = 0; i < lvl.night.grieverCount; ++i) {
                grivers.push_back({ lvl.grieverSpawnX, lvl.grieverSpawnY });
            }
        }
        else {
            isNight = false;
            levelTriggered = false;
        }
        };

    resetLevel();

    while (isWindowOpen()) {

        if (!isPlayerAlive) {
            drawDeathScreen(isLiana ? "Caught in toxic lianas!" : "Eaten by a Griver!");
            delayFrame(2.0f);

            resetLevel();
            continue;
        }

        char move = getMoveInput();

        if (move != 0 && !currentMap.empty()) {
            int oldX = playerX;
            int oldY = playerY;

            if (slidePlayer(currentMap, playerX, playerY, move)) {
                moveCounter++;
                isLiana = checkLianaDeath(currentMap, playerX, playerY);

                if (abs(playerX - oldX) > 0 || abs(playerY - oldY) > 0) {
                    int stepX = (playerX > oldX) ? 1 : ((playerX < oldX) ? -1 : 0);
                    int stepY = (playerY > oldY) ? 1 :
                        ((playerY < oldY) ? -1 : 0);
                    int curX = oldX + stepX;
                    int curY = oldY + stepY;

                    while (true) {
                        drawMap(currentMap, curX, curY, isPlayerAlive, isLiana, isNight, grivers, currentLevel + 1, collectedMaps);
                        delayFrame(0.04f);

                        if (curX == playerX && curY == playerY) break;
                        curX += stepX;
                        curY += stepY;
                    }
                }
            }
        }

        if (isLiana) {
            drawMap(currentMap, playerX, playerY, true, true, isNight, grivers, currentLevel + 1, collectedMaps);
            delayFrame(0.6f);
            isPlayerAlive = false;
            continue;
        }

        checkItems(currentMap, playerX, playerY, collectedMaps, currentLevel + 1);

        if (!currentMap.empty() && currentMap[playerY][playerX] == 'E') {
            if (currentLevel == 3) {
                drawWinScreen();
                delayFrame(3.0f);
                break;
            }
            else {
                currentLevel++;
                resetLevel();
                continue;
            }
        }

        const auto& lvl = levels[currentLevel];

        if (lvl.night.enabled && !lvl.night.spawnAtPlayerStart && !levelTriggered) {
            if (playerX == lvl.night.nightTriggerX && playerY == lvl.night.nightTriggerY) {
                isNight = true;
                levelTriggered = true;
                for (int i = 0; i < lvl.night.grieverCount; ++i) {
                    grivers.push_back({ lvl.grieverSpawnX, lvl.grieverSpawnY });
                }
            }
        }

        bool canGriversMove = !grivers.empty();
        if (lvl.night.spawnAtPlayerStart && moveCounter < lvl.night.triggerAfterMoves) {
            canGriversMove = false;
        }

        float dt = 0.016f;

        if (canGriversMove) {
            griverStepTimer += dt;

            if (griverStepTimer >= GRIVER_STEP_INTERVAL) {
                griverStepTimer = 0.0f;
                moveGrivers(currentMap, grivers, playerX, playerY);
            }

            for (auto& g : grivers) {
                if (g.fx < 0) {
                    g.fx = (float)g.x;
                    g.fy = (float)g.y;
                }

                g.fx += (g.x - g.fx) * 10.0f * dt;
                g.fy += (g.y - g.fy) * 10.0f * dt;

                if (g.x == playerX && g.y == playerY) {
                    isPlayerAlive = false;
                    break;
                }
            }
        }

        if (!currentMap.empty()) {
            drawMap(currentMap, playerX, playerY, isPlayerAlive, isLiana, isNight, grivers, currentLevel + 1, collectedMaps);
        }
        delayFrame(0.01f);
    }

    cleanGrafic();
    return 0;
}