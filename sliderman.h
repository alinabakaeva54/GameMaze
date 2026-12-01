#pragma once
#include <vector>
#include <string>
#include "grafic.h"

// Скольжение игрока до стены или лианы
bool slidePlayer(const std::vector<std::string>& map, int& px, int& py, char dir);

// Движение гриверов к игроку
void moveGrivers(const std::vector<std::string>& map, std::vector<Griver>& grivers, int playerX, int playerY);

// Сбор карты
void checkItems(std::vector<std::string>& map, int px, int py, std::vector<bool>& collectedMaps, int level);

// Проверка смерти от лианы
bool checkLianaDeath(const std::vector<std::string>& map, int px, int py);