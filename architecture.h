#pragma once
#include <vector>
#include <string>

struct LevelData {
    std::vector<std::string> map;
    int startX;
    int startY;
    int grieverSpawnX;
    int grieverSpawnY;
};

const int TOTAL_LEVELS = 4;
const int GRIEVER_TRIGGER_DISTANCE = 5;

std::vector<LevelData> getLevels();