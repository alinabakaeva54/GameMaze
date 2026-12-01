#include "architecture.h"
#include "grafic.h"
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <ctime>
#include "raylib.h"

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

        if (nextY < 0 || nextY >= (int)map.size() ||
            nextX < 0 || nextX >= (int)map[nextY].size()) break;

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
        if (g.x != playerX) {
            int dx = (playerX > g.x) ? 1 : -1;
            if (g.x + dx >= 0 && g.x + dx < (int)map[0].size() && map[g.y][g.x + dx] != '#') {
                g.x += dx;
            }
        }
        else if (g.y != playerY) {
            int dy = (playerY > g.y) ? 1 : -1;
            if (g.y + dy >= 0 && g.y + dy < (int)map.size() && map[g.y + dy][g.x] != '#') {
                g.y += dy;
            }
        }
    }
}

void checkItems(vector<string>& map, int px, int py, vector<bool>& collectedMaps, int level) {
    if (py >= 0 && py < (int)map.size() && px >= 0 && px < (int)map[py].size()) {
        if (map[py][px] == 'M') {
            map[py][px] = ' ';
            if (level >= 1 && level <= 3) {
                collectedMaps[level - 1] = true;
            }
        }
    }
}

bool checkLianaDeath(const vector<string>& map, int px, int py) {
    if (py >= 0 && py < (int)map.size() && px >= 0 && px < (int)map[py].size()) {
        return map[py][px] == 'L';
    }
    return false;
}

// ============================================================
// Главная функция — с интеграцией архитектуры
// ============================================================

int main() {
    initGrafic(900, 700);

    // Загружаем все уровни из архитектуры
    vector<LevelData> levels = getLevels();

    int currentLevel = 0;
    vector<bool> collectedMaps = { false, false, false };

    int playerX = 0, playerY = 0;
    bool isPlayerAlive = true;
    bool isLiana = false;
    bool isNight = false;

    int moveCounter = 0;
    bool grieverSpawned = false;
    bool grieverCanMove = false;
    vector<Griver> grivers;

    vector<string> currentMap;

    auto resetLevel = [&]() {
        LevelData& lvl = levels[currentLevel];
        currentMap = lvl.map;
        playerX = lvl.startX;
        playerY = lvl.startY;

        isPlayerAlive = true;
        isLiana = false;
        isNight = false;
        grieverSpawned = false;
        grieverCanMove = false;
        grivers.clear();
        moveCounter = 0;

        // Для 4 уровня: гривер стартует на позиции игрока, но стоит
        NightSettings& ns = lvl.night;
        if (ns.enabled && ns.spawnAtPlayerStart) {
            for (int i = 0; i < ns.grieverCount; i++) {
                grivers.push_back({ playerX, playerY });
            }
            grieverSpawned = true;
            isNight = true;
        }
        };

    resetLevel();

    while (isWindowOpen()) {

        // Экран смерти
        if (!isPlayerAlive) {
            drawDeathScreen(isLiana ? "Caught in toxic lianas!" : "Eaten by a Griver!");
            delayFrame(2.0f);
            resetLevel();
            continue;
        }

        // Блокировка 4 уровня без трёх карт
        if (currentLevel == 3 &&
            !(collectedMaps[0] && collectedMaps[1] && collectedMaps[2])) {
            drawLockedSector(collectedMaps);
            delayFrame(0.1f);
            if (IsKeyPressed(KEY_ESCAPE)) {
                currentLevel = 0;
                resetLevel();
            }
            continue;
        }

        // Ввод и скольжение
        char move = getMoveInput();
        bool hasMoved = false;

        if (move != 0 && !currentMap.empty()) {
            int oldX = playerX;
            int oldY = playerY;

            if (slidePlayer(currentMap, playerX, playerY, move)) {
                hasMoved = true;
                isLiana = checkLianaDeath(currentMap, playerX, playerY);

                // Анимация скольжения
                if (abs(playerX - oldX) > 0 || abs(playerY - oldY) > 0) {
                    int stepX = (playerX > oldX) ? 1 : ((playerX < oldX) ? -1 : 0);
                    int stepY = (playerY > oldY) ? 1 : ((playerY < oldY) ? -1 : 0);
                    int curX = oldX + stepX;
                    int curY = oldY + stepY;

                    while (true) {
                        drawMap(currentMap, curX, curY, isPlayerAlive,
                            isNight, isLiana, grivers,
                            currentLevel + 1, collectedMaps);
                        delayFrame(0.04f);

                        if (curX == playerX && curY == playerY) break;
                        curX += stepX;
                        curY += stepY;
                    }
                }
            }
        }

        // Мгновенная смерть от лианы
        if (isLiana) {
            drawMap(currentMap, playerX, playerY, true, isNight, true,
                grivers, currentLevel + 1, collectedMaps);
            delayFrame(0.6f);
            isPlayerAlive = false;
            continue;
        }

        // Сбор карты
        checkItems(currentMap, playerX, playerY, collectedMaps, currentLevel + 1);

        // Проверка выхода
        if (!currentMap.empty() && currentMap[playerY][playerX] == 'E') {
            if (currentLevel == 3) {
                drawWinScreen();
                delayFrame(3.0f);
                break;
            }
            else if (collectedMaps[currentLevel]) {
                currentLevel++;
                resetLevel();
                continue;
            }
            else {
                drawDeathScreen("You didn't find the map!");
                delayFrame(2.0f);
                resetLevel();
                continue;
            }
        }

        // Ходы после движения
        if (hasMoved) {
            moveCounter++;

            LevelData& lvl = levels[currentLevel];
            NightSettings& ns = lvl.night;

            // Спавн гривера по расстоянию (уровни 2 и 3)
            if (ns.enabled && !ns.spawnAtPlayerStart &&
                ns.triggerDistance > 0 && !grieverSpawned) {
                int dist = abs(playerX - lvl.grieverSpawnX) +
                    abs(playerY - lvl.grieverSpawnY);
                if (dist <= ns.triggerDistance) {
                    for (int i = 0; i < ns.grieverCount; i++) {
                        grivers.push_back({ lvl.grieverSpawnX, lvl.grieverSpawnY });
                    }
                    grieverSpawned = true;
                    isNight = true;
                    grieverCanMove = true;
                }
            }

            // Разрешение движения гривера (для 4 уровня — через 5 ходов)
            if (grieverSpawned && ns.grieverStartDelay > 0 &&
                moveCounter >= ns.grieverStartDelay) {
                grieverCanMove = true;
            }

            // Движение гриверов
            if (grieverCanMove) {
                moveGrivers(currentMap, grivers, playerX, playerY);
            }

            // Проверка столкновения с гривером
            for (const auto& g : grivers) {
                if (g.x == playerX && g.y == playerY) {
                    isPlayerAlive = false;
                    break;
                }
            }
        }

        // Отрисовка кадра
        if (!currentMap.empty()) {
            drawMap(currentMap, playerX, playerY, isPlayerAlive,
                isNight, isLiana, grivers,
                currentLevel + 1, collectedMaps);
        }
        delayFrame(0.01f);
    }

    cleanGrafic();
    return 0;
}