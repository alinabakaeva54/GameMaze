#include "grafic.h"
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <ctime>

using namespace std;

struct Level {
    vector<string> map;
    int startX, startY;
};

Level createLevel(const vector<string>& mapData) {
    Level lvl;
    lvl.map = mapData;
    lvl.startX = 0; lvl.startY = 0;
    for (int y = 0; y < lvl.map.size(); ++y) {
        for (int x = 0; x < lvl.map[y].size(); ++x) {
            if (lvl.map[y][x] == 'P') {
                lvl.startX = x;
                lvl.startY = y;
                lvl.map[y][x] = ' ';
            }
        }
    }
    return lvl;
}

vector<Level> levels;

void initLevels() {
    levels.clear();

    levels.push_back(createLevel({
        "     #          ",
        "     #          ",
        "     #    ####  ",
        "     ######  #  ",
        "             #  ",
        " #######  ####  ",
        " #L    #  #     ",
        " ##### #  #     ",
        "     # #  #     ",
        "     ###  ####  ",
        "P               "
        }));

    levels.push_back(createLevel({
        "         #   #  ",
        " ####### # # # #",
        " #     # # # # #",
        " # ### # # # # #",
        " # #   # # # # #",
        " # # #### # # # #",
        " # #      # # # #",
        " # ######## # # #",
        " #          # # #",
        " ############ # #",
        "P              #"
        }));

    levels.push_back(createLevel({
        "        #       ",
        " ###### # ##### ",
        " #    # # #   # ",
        " # ## # # # # # ",
        " # #  # # # # # ",
        " # # ## # # # # ",
        " # #    # # # # ",
        " # ###### # # # ",
        " #        # # # ",
        " ########## # # ",
        "P             # "
        }));

    levels.push_back(createLevel({
        "################",
        "#P             #",
        "# ########### ##",
        "# #         #  #",
        "# # ####### # ##",
        "# # #     # #  #",
        "# # # ### # ####",
        "# # # # # #    #",
        "# # # # # ######",
        "# # # # #      #",
        "# # # # ########",
        "# # # #        #",
        "# # # ######## #",
        "# # #        # #",
        "# # ######## # #",
        "# #          #E#",
        "# ############ #",
        "################"
        }));
}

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
        if (g.x != playerX) {
            int dx = (playerX > g.x) ? 1 : -1;
            if (g.x + dx >= 0 && g.x + dx < map[0].size() && map[g.y][g.x + dx] != '#') {
                g.x += dx;
            }
        }
        else if (g.y != playerY) {
            int dy = (playerY > g.y) ? 1 : -1;
            if (g.y + dy >= 0 && g.y + dy < map.size() && map[g.y + dy][g.x] != '#') {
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
    initLevels();

    int currentLevel = 0;
    vector<bool> collectedMaps = { false, false, false };
    int playerX, playerY;
    bool isPlayerAlive = true;
    bool isLiana = false;
    bool isNight = false;

    int moveCounter = 0;
    int griverSpawnDelay = 5;
    vector<Griver> grivers;

    auto resetLevel = [&]() {
        playerX = levels[currentLevel].startX;
        playerY = levels[currentLevel].startY;
        isPlayerAlive = true;
        isLiana = false;
        grivers.clear();
        moveCounter = 0;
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
        bool hasMoved = false;

        if (move != 0) {
            int oldX = playerX;
            int oldY = playerY;

            if (slidePlayer(levels[currentLevel].map, playerX, playerY, move)) {
                hasMoved = true;
                isLiana = checkLianaDeath(levels[currentLevel].map, playerX, playerY);

                if (abs(playerX - oldX) > 0 || abs(playerY - oldY) > 0) {
                    int stepX = (playerX > oldX) ? 1 : ((playerX < oldX) ? -1 : 0);
                    int stepY = (playerY > oldY) ? 1 : ((playerY < oldY) ? -1 : 0);
                    int curX = oldX + stepX;
                    int curY = oldY + stepY;

                    while (true) {
                        drawMap(levels[currentLevel].map, curX, curY, isPlayerAlive, isLiana, isNight, grivers, currentLevel + 1, collectedMaps);
                        delayFrame(0.04f);

                        if (curX == playerX && curY == playerY) break;
                        curX += stepX;
                        curY += stepY;
                    }
                }
            }
        }

        if (isLiana) {
            drawMap(levels[currentLevel].map, playerX, playerY, true, true, isNight, grivers, currentLevel + 1, collectedMaps);
            delayFrame(0.6f);
            isPlayerAlive = false;
            continue;
        }

        checkItems(levels[currentLevel].map, playerX, playerY, collectedMaps, currentLevel + 1);

        if (levels[currentLevel].map[playerY][playerX] == 'E') {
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

        if (hasMoved) {
            moveCounter++;
            if (moveCounter >= griverSpawnDelay && grivers.empty()) {
                grivers.push_back({ 1, 1 });
            }

            moveGrivers(levels[currentLevel].map, grivers, playerX, playerY);

            for (const auto& g : grivers) {
                if (g.x == playerX && g.y == playerY) {
                    isPlayerAlive = false;
                    break;
                }
            }
        }

        drawMap(levels[currentLevel].map, playerX, playerY, isPlayerAlive, isLiana, isNight, grivers, currentLevel + 1, collectedMaps);
        delayFrame(0.01f);
    }

    cleanGrafic();
    return 0;
}