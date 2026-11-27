#include "screen.h"

Screen::Screen(limine_framebuffer_response* frameBufferResponse) : frameBufferResponse_(frameBufferResponse) {
    if (frameBufferResponse_ == nullptr or frameBufferResponse_->framebuffer_count == 0) Stop();

    // There is a frame buffer for every display
    // Validate and clear them all
    for (size_t i{ 0 }; i < frameBufferResponse_->framebuffer_count; i++) {
        auto& framebuffer = *frameBufferResponse_->framebuffers[i];

        // Validate frame buffer
        if (framebuffer.memory_model != LIMINE_FRAMEBUFFER_RGB || framebuffer.bpp != 32) Stop();

        auto* pixels = (volatile uint32_t*)(framebuffer.address);
        const auto stride = framebuffer.pitch / sizeof(*pixels);

        // Set frame buffer pixles to black
        for (size_t y{ 0 }; y < framebuffer.height; ++y) {
            for (size_t x{ 0 }; x < framebuffer.width; ++x) {

                pixels[y * stride + x] = 0;
            }
        }
    }
};