
#include <Arduino.h>
#include <Arduino_LED_Matrix.h>

#include "matrix_display.hpp"

extern Arduino_LED_Matrix matrix;

void MatrixDisplay::begin() {
    matrix.begin();
    matrix.setGrayscaleBits(1);

    clear();
}

void MatrixDisplay::render(const LifeWorld& world) {
    for (int y = 0; y < GRID_HEIGHT; ++y) {
        for (int x = 0; x < GRID_WIDTH; ++x) {
            int i = y * GRID_WIDTH + x;

            frame[i] =
                world.getCell(x, y) == Cell::ALIVE
                ? 1
                : 0;
        }
    }

    matrix.draw(frame);
}

void MatrixDisplay::clear() {
    for (int i = 0; i < GRID_SIZE; ++i) {
        frame[i] = 0;
    }

    matrix.draw(frame);
}
