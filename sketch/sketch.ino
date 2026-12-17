
#include <Arduino.h>
#include <Arduino_LED_Matrix.h>

#include "src/matrix_display.hpp"
#include "src/life_world.hpp"
#include "src/pattern.hpp"

Arduino_LED_Matrix matrix;

LifeWorld world;
MatrixDisplay display;

constexpr uint32_t UPDATE_INTERVAL = 400;
constexpr uint8_t INITIAL_DENSITY = 30;

uint32_t last_update = 0;

void setup() {
    Serial.begin(115200);

    display.begin();
    loadComplexPattern(world);
    display.render(world);

    last_update = millis();

    Serial.println("UNO Q - Conway's Game of Life");
    Serial.println("Topology: Toroidal");
    Serial.println("Grid: 13 x 8");
}

void loop() {
    uint32_t now = millis();

    if (now - last_update >= UPDATE_INTERVAL) {
        last_update = now;

        world.step();
        display.render(world);

        Serial.print("Generation: ");
        Serial.print(world.generation());

        Serial.print(" | Population: ");
        Serial.println(world.population());
    }
}
