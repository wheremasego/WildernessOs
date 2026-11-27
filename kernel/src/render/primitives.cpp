#include "primitives.h"

void DrawPixle(limine_framebuffer& frameBuffer, size_t xPos, size_t yPos, uint32_t color) {
    if (xPos >= frameBuffer.width or yPos >= frameBuffer.height) return;
 
    auto* pixels{ (volatile uint32_t*)(frameBuffer.address) };
    const auto stride{ frameBuffer.pitch / sizeof(*pixels) };

    pixels[yPos * stride + xPos] = color;
}

void DrawRectangle(limine_framebuffer& frameBuffer, size_t height, size_t width, size_t xPos, size_t yPos, uint32_t color) {
    if (xPos + width >= frameBuffer.width or yPos + height >= frameBuffer.height or
        width > frameBuffer.width - xPos or height > frameBuffer.height - yPos) return;

    auto* pixels = (volatile uint32_t*)(frameBuffer.address);
    const auto stride = frameBuffer.pitch / sizeof(*pixels);

    for (size_t y{ yPos }; y < yPos + height; y++) {
        for (size_t x{ xPos }; x < xPos + width; x++) {
            pixels[y * stride + x] = color;
        }
    }
}


// check the square around the circle and check that each point meets
// (x-h)^2 + (y-k)^2 = r^2


void DrawCircle(limine_framebuffer& frameBuffer, size_t xPos, size_t yPos, size_t diam) {

}