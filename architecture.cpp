#include "architecture.h"

std::vector<LevelData> getLevels() {
    std::vector<LevelData> levels;

    // === УРОВЕНЬ 1 ===
    LevelData lvl1;
    lvl1.map = {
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
    };
    lvl1.startX = 0; lvl1.startY = 10; // Координаты 'P'
    lvl1.grieverSpawnX = -1; lvl1.grieverSpawnY = -1; // Гривера нет
    levels.push_back(lvl1);

    // === УРОВЕНЬ 2 ===
    LevelData lvl2;
    lvl2.map = {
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
    };
    lvl2.startX = 0; lvl2.startY = 10;
    lvl2.grieverSpawnX = 7; lvl2.grieverSpawnY = 5; // Красная точка (примерно центр)
    levels.push_back(lvl2);

    // === УРОВЕНЬ 3 ===
    LevelData lvl3;
    lvl3.map = {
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
    };
    lvl3.startX = 0; lvl3.startY = 10;
    lvl3.grieverSpawnX = 8; lvl3.grieverSpawnY = 5; // Красная точка
    levels.push_back(lvl3);

    // === УРОВЕНЬ 4 (ФИНАЛ) ===
    LevelData lvl4;
    lvl4.map = {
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
    };
    lvl4.startX = 1; lvl4.startY = 1;
    lvl4.grieverSpawnX = 1; lvl4.grieverSpawnY = 1; // Стартует с игроком
    levels.push_back(lvl4);

    return levels;
}