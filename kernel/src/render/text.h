#include <limine.h>
#include <cstddef>
#include "ascii.h"
#include "primitives.h"

inline void DrawAsciiCharacter(limine_framebuffer& frameBuffer, short xPos, short yPos, char character) {
    const auto index = (unsigned char)character;

    if (index >= 128) return;

    const auto& glyph = ascii[index];
    for (size_t row = 0; row < 8; ++row) {
        for (size_t col = 0; col < 8; ++col) {
            if (glyph[row] & (1u << col)) DrawPixle(frameBuffer, xPos + col, yPos + row, 0);
        }
    }
}

inline void DrawAsciiText(limine_framebuffer& frameBuffer, size_t xPos, size_t yPos, const char* text) {
    size_t x{ xPos }, y{ yPos };

    for (int i{ 0 }; text[i] != '\0'; i++) {
        if (text[i] == '\n') {
            x = xPos;
            y += 10;

            continue;
        }

        if (text[i] == '\r') {
            x = xPos;
            
            continue;
        }

        DrawAsciiCharacter(frameBuffer, 2 + 8 * x, 2 + y, text[i]);
        x++;
    }
}