#include "pattern.hpp"

void loadPattern(LifeWorld& world, PatternType type) {
    world.clear();

    switch (type) {
        case PatternType::BLOCK:
            world.setCell(5, 3, Cell::ALIVE);
            world.setCell(6, 3, Cell::ALIVE);
            world.setCell(5, 4, Cell::ALIVE);
            world.setCell(6, 4, Cell::ALIVE);
            break;

        case PatternType::BLINKER:
            world.setCell(5, 3, Cell::ALIVE);
            world.setCell(6, 3, Cell::ALIVE);
            world.setCell(7, 3, Cell::ALIVE);
            break;

        case PatternType::GLIDER:
            world.setCell(5, 2, Cell::ALIVE);
            world.setCell(6, 3, Cell::ALIVE);
            world.setCell(4, 4, Cell::ALIVE);
            world.setCell(5, 4, Cell::ALIVE);
            world.setCell(6, 4, Cell::ALIVE);
            break;

        case PatternType::RANDOM:
            world.randomize(0x12345678, 30);
            break;
    }
}

void loadComplexPattern(LifeWorld& world) {
    /*static const char* pattern[GRID_HEIGHT] = {
        "..##...#.....",
        ".#..##...#...",
        "###...#..##..",
        "...##.###...#",
        "#..#...##.#..",
        ".##...#...##.",
        "..#.#.##..#..",
        "#...##...#..."
    };*/
    static const char* pattern[GRID_HEIGHT] = {
        "#...##.####.#",
        "#.##......###",
        "#####.......#",
        "##...##..##..",
        ".#....##....#",
        "..###..#..###",
        "##..#....##.#",
        ".#####..###.."
    };
    world.clear();

    for (int y = 0; y < GRID_HEIGHT; ++y) {
        for (int x = 0; x < GRID_WIDTH; ++x) {
            if (pattern[y][x] == '#') {
                world.setCell(x, y, Cell::ALIVE);
            }
        }
    }
}