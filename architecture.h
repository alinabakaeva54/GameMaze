#pragma once
#include <vector>
#include <string>
#include "grafic.h"

// Настройки ночи для уровня
struct NightSettings {
    bool enabled;                    
    int triggerAfterMoves;           
    int triggerDistance;             
    int grieverCount;                
    int grieverStartDelay;           
    bool spawnAtPlayerStart;         
};

// Структура уровня
struct LevelData {
    std::vector<std::string> map;
    int startX;
    int startY;
    int grieverSpawnX;               
    int grieverSpawnY;
    NightSettings night;             
};

const int TOTAL_LEVELS = 4;

std::vector<LevelData> getLevels();