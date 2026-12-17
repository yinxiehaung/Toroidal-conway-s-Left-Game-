#pragma once

#include "life_world.hpp"

enum class PatternType {
    RANDOM,
    BLOCK,
    BLINKER,
    GLIDER
};

void loadPattern(LifeWorld& world, PatternType type);
void loadComplexPattern(LifeWorld& world);