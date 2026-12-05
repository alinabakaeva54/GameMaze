#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <ctime>

using namespace std;
const int   WINDOW_WIDTH = 900;
const int   WINDOW_HEIGHT = 700;

const float GRIVER_STEP_INTERVAL = 0.45f;
const float FRAME_DT = 0.016f;
const float PLAYER_STEP_DELAY = 0.04f;
const float LIANA_DEATH_DELAY = 0.6f;
const float DEATH_SCREEN_DELAY = 2.0f;
const float WIN_SCREEN_DELAY = 3.0f;
const float MAIN_LOOP_DELAY = 0.01f;
const float GRIVER_SMOOTH_FACTOR = 10.0f;

const int   TOTAL_LEVELS = 4;
const int   TOTAL_MAPS = 3;
const char  TILE_WALL = '#';
const char  TILE_LIANA = 'L';
const char  TILE_MAP = 'M';
const char  TILE_EXIT = 'E';
const char  TILE_EMPTY = ' ';
struct Griver {
    int   x;
    int   y;
    float fx;
    float fy;
};

struct NightConfig {
    bool enabled;
    bool spawnAtPlayerStart;
    int  grieverCount;
    int  nightTriggerX;
    int  nightTriggerY;
    int  triggerAfterMoves;
};

struct LevelData {
    vector<string> map;
    int            startX;
    int            startY;
    int            grieverSpawnX;
    int            grieverSpawnY;
    NightConfig    night;
};
void initGrafic(int w, int h);
void cleanGrafic();
bool isWindowOpen();
char getMoveInput();
void delayFrame(float seconds);

void drawMap(const vector<string>& map,
    int px, int py,
    bool isPlayerAlive, bool isLiana, bool isNight,
    const vector<Griver>& grivers,
    int levelNumber,
    const vector<bool>& collectedMaps);

void drawDeathScreen(const string& message);
void drawWinScreen();
vector<LevelData> getLevels();
bool slidePlayer(const vector<string>& map, int& px, int& py, char dir);

void moveGrivers(const vector<string>& map,
    vector<Griver>& grivers,
    int playerX, int playerY);

void checkItems(vector<string>& map, int px, int py,
    vector<bool>& collectedMaps, int level);

bool checkLianaDeath(const vector<string>& map, int px, int py);
