
#include "life_world.hpp"

LifeWorld::LifeWorld()
    : generation_count(0),
      rng_state(1) {
    clear();
}

void LifeWorld::initialize() {
    clear();
}

void LifeWorld::clear() {
    for (int i = 0; i < GRID_SIZE; ++i) {
        current[i] = Cell::DEAD;
        next[i] = Cell::DEAD;
    }

    generation_count = 0;
}

void LifeWorld::randomize(uint32_t seed, uint8_t density) {
    rng_state = seed ? seed : 1;

    clear();

    if (density > 100)
        density = 100;

    for (int i = 0; i < GRID_SIZE; ++i) {
        current[i] = (random() % 100 < density)
                   ? Cell::ALIVE
                   : Cell::DEAD;
    }
}

bool LifeWorld::inBounds(int x, int y) {
    return x >= 0 && x < GRID_WIDTH &&
           y >= 0 && y < GRID_HEIGHT;
}

int LifeWorld::wrapX(int x) {
    return ((x % GRID_WIDTH) + GRID_WIDTH) % GRID_WIDTH;
}

int LifeWorld::wrapY(int y) {
    return ((y % GRID_HEIGHT) + GRID_HEIGHT) % GRID_HEIGHT;
}

void LifeWorld::setCell(int x, int y, Cell state) {
    if (!inBounds(x, y))
        return;

    current[index(x, y)] = state;
}

Cell LifeWorld::getCell(int x, int y) const {
    return current[index(wrapX(x), wrapY(y))];
}

int LifeWorld::countNeighbors(int x, int y) const {
    int count = 0;

    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0)
                continue;

            int nx = wrapX(x + dx);
            int ny = wrapY(y + dy);

            if (current[index(nx, ny)] == Cell::ALIVE)
                ++count;
        }
    }

    return count;
}

void LifeWorld::step() {
    for (int y = 0; y < GRID_HEIGHT; ++y) {
        for (int x = 0; x < GRID_WIDTH; ++x) {
            int neighbors = countNeighbors(x, y);

            Cell state = current[index(x, y)];

            if (state == Cell::ALIVE) {
                next[index(x, y)] =
                    (neighbors == 2 || neighbors == 3)
                    ? Cell::ALIVE
                    : Cell::DEAD;
            } else {
                next[index(x, y)] =
                    (neighbors == 3)
                    ? Cell::ALIVE
                    : Cell::DEAD;
            }
        }
    }

    for (int i = 0; i < GRID_SIZE; ++i) {
        current[i] = next[i];
    }

    ++generation_count;
}

uint32_t LifeWorld::generation() const {
    return generation_count;
}

uint16_t LifeWorld::population() const {
    uint16_t count = 0;

    for (int i = 0; i < GRID_SIZE; ++i) {
        if (current[i] == Cell::ALIVE)
            ++count;
    }

    return count;
}

uint32_t LifeWorld::random() {
    uint32_t x = rng_state;

    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;

    rng_state = x;

    return x;
}
