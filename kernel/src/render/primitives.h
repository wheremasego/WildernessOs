#include <limine.h>
#include <stdint.h>
#include <cstddef>

void DrawPixle(limine_framebuffer& frameBuffer, size_t xPos, size_t yPos, uint32_t color);
void DrawRectangle(limine_framebuffer& frameBuffer, size_t height, size_t width, size_t xPos, size_t yPos, uint32_t color);
void DrawCircle(limine_framebuffer& frameBuffer, size_t xPos, size_t yPos, size_t diamater);