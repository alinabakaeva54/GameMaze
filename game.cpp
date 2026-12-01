#include "game.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>

namespace {
    GameState state;
    
    // УРОВЕНЬ 1: Старт внизу справа, выход вверху
    // Размер: 20x30
    const std::vector<std::string> level1 = {
        "####################",
        "#..................#",
        "#.################.#",
        "#.#..............#.#",
        "#.#.############.#.#",
        "#.#.#..........#.#.#",
        "#.#.#.########.#.#.#",
        "#.#.#.#......#.#.#.#",
        "#.#.#.#.####.#.#.#.#",
        "#.#.#.#.#..#.#.#.#.#",
        "#.#.#.#.#M.#.#.#.#.#",
        "#.#.#.#.####.#.#.#.#",
        "#.#.#.#......#.#.#.#",
        "#.#.#.########.#.#.#",
        "#.#.#..........#.#.#",
        "#.#.############.#.#",
        "#.#..............#.#",
        "#.################.#",
        "#..................#",
        "####################"
    };
    
    // УРОВЕНЬ 2: Старт вверху слева, триггер в центре, Гривер справа, выход внизу справа
    // Размер: 20x20
    const std::vector<std::string> level2 = {
        "####################",
        "#S.................#",
        "#.################.#",
        "#.#..............#.#",
        "#.#.############.#.#",
        "#.#.#..........#.#.#",
        "#.#.#.########.#.#.#",
        "#.#.#.#......#.#.#.#",
        "#.#.#.#.####.#.#.#.#",
        "#.#.#.#.#T.#.#.#.#.#",
        "#.#.#.#.####.#.#.#.#",
        "#.#.#.#......#.#.#.#",
        "#.#.#.########.#.#.#",
        "#.#.#..........#.#.#",
        "#.#.############.#.#",
        "#.#..............#.#",
        "#.################.#",
        "#................G.#",
        "#..................#",
        "####################"
    };
    
    // УРОВЕНЬ 3: Старт слева, выход вверху справа, карта внизу
    // Размер: 20x20
    const std::vector<std::string> level3 = {
        "####################",
        "#..................#",
        "#.################.#",
        "#.#..............#.#",
        "#.#.############.#.#",
        "#.#.#..........#.#.#",
        "#.#.#.########.#.#.#",
        "#.#.#.#......#.#.#.#",
        "#.#.#.#.####.#.#.#.#",
        "#.#.#.#.#..#.#.#.#.#",
        "#.#.#.#.#M.#.#.#.#.#",
        "#.#.#.#.####.#.#.#.#",
        "#.#.#.#......#.#.#.#",
        "#.#.#.########.#.#.#",
        "#.#.#..........#.#.#",
        "#.#.############.#.#",
        "#.#..............#.#",
        "#.################.#",
        "#S.................#",
        "####################"
    };
    
    // УРОВЕНЬ 4: Старт внизу слева, Гривер вверху (появляется сразу), выход вверху
    // Размер: 20x30
    const std::vector<std::string> level4 = {
        "####################",
        "#G.................#",
        "#.################.#",
        "#.#..............#.#",
        "#.#.############.#.#",
        "#.#.#..........#.#.#",
        "#.#.#.########.#.#.#",
        "#.#.#.#......#.#.#.#",
        "#.#.#.#.####.#.#.#.#",
        "#.#.#.#.#..#.#.#.#.#",
        "#.#.#.#.#..#.#.#.#.#",
        "#.#.#.#.####.#.#.#.#",
        "#.#.#.#......#.#.#.#",
        "#.#.#.########.#.#.#",
        "#.#.#..........#.#.#",
        "#.#.############.#.#",
        "#.#..............#.#",
        "#.################.#",
        "#S.................#",
        "####################"
    };
}

void initGame() {
    state.currentLevel = 1;
    state.collectedMaps = {false, false, false};
    state.isPlayerAlive = true;
    state.isNight = false;
    state.isLiana = false;
    state.movesSinceStart = 0;
    state.grieverActivated = false;
    state.gameWon = false;
    state.levelComplete = false;
    
    loadLevel(1);
}

void loadLevel(int level) {
    if (level < 1 || level > 4) return;
    
    state.currentLevel = level;
    state.isPlayerAlive = true;
    state.isNight = false;
    state.isLiana = false;
    state.movesSinceStart = 0;
    state.grieverActivated = false;
    state.levelComplete = false;
    state.grivers.clear();
    
    // Загружаем карту уровня
    switch (level) {
        case 1:
            state.currentMap = level1;
            state.playerStartX = 18;
            state.playerStartY = 18;
            break;
        case 2:
            state.currentMap = level2;
            state.playerStartX = 1;
            state.playerStartY = 1;
            break;
        case 3:
            state.currentMap = level3;
            state.playerStartX = 1;
            state.playerStartY = 18;
            break;
        case 4:
            state.currentMap = level4;
            state.playerStartX = 1;
            state.playerStartY = 18;
            // Гривер появляется сразу на позиции G
            state.grivers.push_back({1, 1});
            state.isNight = true;
            break;
    }
    
    state.playerX = state.playerStartX;
    state.playerY = state.playerStartY;
}

void slidePlayer(int dx, int dy) {
    if (!state.isPlayerAlive || state.levelComplete) return;
    
    int newX = state.playerX;
    int newY = state.playerY;
    
    // Скользим до стены
    while (true) {
        int nextX = newX + dx;
        int nextY = newY + dy;
        
        // Проверяем границы
        if (nextY < 0 || nextY >= (int)state.currentMap.size() || 
            nextX < 0 || nextX >= (int)state.currentMap[nextY].size()) {
            break;
        }
        
        char cell = state.currentMap[nextY][nextX];
        
        // Стена
        if (cell == '#') {
            break;
        }
        
        // Шипы (L) - мгновенная смерть
        if (cell == 'L') {
            state.isLiana = true;
            state.isPlayerAlive = false;
            break;
        }
        
        // Двигаемся
        newX = nextX;
        newY = nextY;
        
        // Собираем карту (M)
        if (cell == 'M') {
            if (state.currentLevel >= 1 && state.currentLevel <= 3) {
                state.collectedMaps[state.currentLevel - 1] = true;
            }
        }
    }
    
    // Обновляем позицию
    state.playerX = newX;
    state.playerY = newY;
    
    // Считаем ходы
    state.movesSinceStart++;
    
    // Для уровня 2: через 5 ходов после триггера (T) появляется Гривер
    if (state.currentLevel == 2 && state.currentMap[newY][newX] == 'T') {
        state.grieverActivated = true;
    }
    
    if (state.grieverActivated && state.movesSinceStart % 5 == 0) {
        state.isNight = true;
        spawnGriever();
    }
}

void spawnGriever() {
    // Спавним Гривера на расстоянии 5-7 клеток от игрока
    int distance = 5 + rand() % 3;
    int attempts = 0;
    
    while (attempts < 100) {
        int dx = (rand() % 3) - 1;
        int dy = (rand() % 3) - 1;
        
        if (dx == 0 && dy == 0) {
            attempts++;
            continue;
        }
        
        int spawnX = state.playerX + dx * distance;
        int spawnY = state.playerY + dy * distance;
        
        // Проверяем границы
        if (spawnY >= 0 && spawnY < (int)state.currentMap.size() && 
            spawnX >= 0 && spawnX < (int)state.currentMap[spawnY].size()) {
            
            char cell = state.currentMap[spawnY][spawnX];
            
            // Проверяем, что клетка пустая
            if (cell == '.' || cell == 'S') {
                // Проверяем, что не занято другим Гривером
                bool occupied = false;
                for (const auto& g : state.grivers) {
                    if (g.x == spawnX && g.y == spawnY) {
                        occupied = true;
                        break;
                    }
                }
                
                if (!occupied) {
                    state.grivers.push_back({spawnX, spawnY});
                    break;
                }
            }
        }
        attempts++;
    }
}

void moveGrievers() {
    if (!state.isNight) return;
    
    for (auto& griever : state.grivers) {
        // Простой ИИ: движемся к игроку
        int dx = 0, dy = 0;
        
        if (griever.x < state.playerX) dx = 1;
        else if (griever.x > state.playerX) dx = -1;
        
        if (griever.y < state.playerY) dy = 1;
        else if (griever.y > state.playerY) dy = -1;
        
        // Пробуем двигаться по X
        if (dx != 0) {
            int newX = griever.x + dx;
            if (newX >= 0 && newX < (int)state.currentMap[griever.y].size()) {
                char cell = state.currentMap[griever.y][newX];
                if (cell != '#' && cell != 'L') {
                    griever.x = newX;
                    continue;
                }
            }
        }
        
        // Пробуем двигаться по Y
        if (dy != 0) {
            int newY = griever.y + dy;
            if (newY >= 0 && newY < (int)state.currentMap.size()) {
                char cell = state.currentMap[newY][griever.x];
                if (cell != '#' && cell != 'L') {
                    griever.y = newY;
                }
            }
        }
    }
}

void update() {
    if (!state.isPlayerAlive || state.levelComplete || state.gameWon) return;
    
    char input = getMoveInput();
    
    if (input != 0) {
        int dx = 0, dy = 0;
        
        switch (input) {
            case 'W': dy = -1; break;
            case 'S': dy = 1; break;
            case 'A': dx = -1; break;
            case 'D': dx = 1; break;
        }
        
        if (dx != 0 || dy != 0) {
            slidePlayer(dx, dy);
            moveGrievers();
            
            // Проверяем столкновение с Гривером
            for (const auto& griever : state.grivers) {
                if (griever.x == state.playerX && griever.y == state.playerY) {
                    state.isPlayerAlive = false;
                    break;
                }
            }
            
            // Проверяем выход (E)
            if (state.currentMap[state.playerY][state.playerX] == 'E') {
                if (state.currentLevel < 4) {
                    // Проверяем, собрана ли карта
                    if (state.collectedMaps[state.currentLevel - 1]) {
                        state.levelComplete = true;
                        loadLevel(state.currentLevel + 1);
                    } else {
                        // Карта не собрана - рестарт
                        restartLevel();
                    }
                } else {
                    // Финальный уровень пройден
                    state.gameWon = true;
                }
            }
        }
    }
}

GameState& getGameState() {
    return state;
}

bool hasAllMaps() {
    return state.collectedMaps[0] && state.collectedMaps[1] && state.collectedMaps[2];
}

void restartLevel() {
    loadLevel(state.currentLevel);
}