#pragma once

#include <stdint.h>

constexpr int GRID_WIDTH = 13;
constexpr int GRID_HEIGHT = 8;
constexpr int GRID_SIZE = GRID_WIDTH * GRID_HEIGHT;

enum class Cell : uint8_t {
    DEAD = 0,
    ALIVE = 1
};

class LifeWorld {
public:
    LifeWorld();

    void initialize();
    void clear();

    void randomize(
        uint32_t seed,
        uint8_t density = 30
    );

    void setCell(int x, int y, Cell state);
    Cell getCell(int x, int y) const;

    void step();

    uint32_t generation() const;
    uint16_t population() const;

private:
    Cell current[GRID_SIZE];
    Cell next[GRID_SIZE];

    uint32_t generation_count;
    uint32_t rng_state;

    static constexpr int index(int x, int y) {
        return y * GRID_WIDTH + x;
    }

    static bool inBounds(int x, int y);

    static int wrapX(int x);
    static int wrapY(int y);

    int countNeighbors(int x, int y) const;

    uint32_t random();
};
