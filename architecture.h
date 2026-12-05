#pragma once
#include <vector>
#include <string>
#include "grafic.h"

struct NightSettings {
    bool enabled;              // ночь вообще есть на уровне
    int triggerAfterMoves;     // для уровня 4: через сколько ХОДОВ активируется гривер
    int nightTriggerX;         // координата X "начала ночи" (уровни 2/3)
    int nightTriggerY;         // координата Y
    int grieverCount;          // сколько гриверов
    int grieverStartDelay;     // задержка движения после спавна (0 = сразу)
    bool spawnAtPlayerStart;   // для уровня 4: гривер стоит на старте игрока
};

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