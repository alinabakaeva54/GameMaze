#include "grafic.h"
initGrafic(int windowWidth, int windowHeight)
Инициализация окна игры.

cleanGrafic()
Закрытие окна и очистка ресурсов.

isWindowOpen()
Возвращает true, если окно открыто(условие для главного цикла).

getMoveInput()
Считывает нажатия клавиш(W, A, S, D или стрелки).Возвращает 'W', 'A', 'S', 'D' или 0.

delayFrame(float seconds)
Пауза на указанное количество секунд(для анимации).

drawMap(const vector<string>&map, int playerX, int playerY, bool isPlayerAlive, bool isLiana, bool isNight, const vector<Griver>&grivers, int level, const vector<bool>&collectedMaps)
Отрисовывает один кадр игры(карту, игрока, гриверов, интерфейс).

drawDeathScreen(const string & reason)
Показывает экран поражения с указанной причиной смерти.

drawLockedSectorScreen(const vector<bool>&collectedMaps)
Показывает экран блокировки 4 - го уровня(если собраны не все карты).

drawWinScreen()
Показывает финальный экран победы.


bool slidePlayer(const vector<string>&map, int& px, int& py, char dir)
Двигает игрока в заданном направлении до стены или лианы.
Возвращает true, если игрок сдвинулся, иначе false.

void moveGrivers(const vector<string>&map, vector<Griver>&grivers, int playerX, int playerY)
Двигает всех гриверов по направлению к игроку(по одной оси за шаг).

void checkItems(vector<string>&map, int px, int py, vector<bool>&collectedMaps, int level)
Проверяет, стоит ли игрок на клетке с картой('M').Если да — собирает её и обновляет collectedMaps.

bool checkLianaDeath(const vector<string>& map, int px, int py)
Проверяет, стоит ли игрок на клетке с лианой('L').Возвращает true, если да.

int main()
Главная функция.Содержит игровой цикл, инициализацию, обработку ввода, логику и вызовы отрисовки.

struct Griver { int x; int y; };
Координаты гривера(объявлена в grafic.h).

int currentLevel            — текущий уровень(0 - 3).
vector<bool> collectedMaps  — статус собранных карт(3 элемента).
int playerX, playerY        — координаты игрока.
bool isPlayerAlive          — жив ли игрок.
bool isLiana                — столкнулся ли игрок с лианой.
bool isNight                — ночь или день.
int moveCounter             — счётчик ходов.
int griverSpawnDelay        — задержка перед появлением гривера(5 ходов).
vector<Griver> grivers      — список активных гриверов.
vector<string> currentMap   — текущая карта уровня.

