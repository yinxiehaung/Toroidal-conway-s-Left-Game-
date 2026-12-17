
#pragma once

#include "life_world.hpp"

class MatrixDisplay {
public:
    void begin();
    void render(const LifeWorld& world);
    void clear();

private:
    uint8_t frame[GRID_SIZE]{};
};
