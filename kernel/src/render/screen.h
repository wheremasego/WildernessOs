#include <limine.h>
#include <stdint.h>
#include <cstddef>
#include "utils.h"

class Screen {
public:
	Screen(limine_framebuffer_response* frameBufferResponse);

private:
	limine_framebuffer_response* frameBufferResponse_;
};
