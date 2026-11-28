#include <limine.h>
#include <cstddef>
#include "ascii.h"
#include "primitives.h"

void DrawAsciiCharacter(limine_framebuffer& frameBuffer, short xPos, short yPos, char character, uint64_t color);
void DrawAsciiText(limine_framebuffer& frameBuffer, size_t xPos, size_t yPos, const char* text, uint64_t color);