#include <limine.h>

#include "utils.h"
#include "serial/com.h"
#include "memory/allocator.h"
#include "render/screen.h"

// ------------------------------------------------------------------------
//                               DO NOT TOUCH
// ------------------------------------------------------------------------

extern "C" {
    int __cxa_atexit(void (*)(void*), void*, void*) { return 0; }
    void __cxa_pure_virtual() { Stop(); }
    void __cxa_deleted_virtual() { Stop(); }
    void* __dso_handle;
    // Not thread safe: replace before statics can be initialised concurrently.
    int __cxa_guard_acquire(uint64_t* guard) { return *(uint8_t*)(guard) == 0; }
    void __cxa_guard_release(uint64_t* guard) { *(uint8_t*)(guard) = 1; }
}

// ------------------------------------------------------------------------
//                              Limine Requests
// ------------------------------------------------------------------------

[[gnu::used, gnu::section(".limine_requests_start")]]
static volatile uint64_t requestStart[] = LIMINE_REQUESTS_START_MARKER;

[[gnu::used, gnu::section(".limine_requests")]]
static volatile uint64_t baseRevision[] = LIMINE_BASE_REVISION(6);

[[gnu::used, gnu::section(".limine_requests")]]
static volatile limine_framebuffer_request framebufferRequest = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0,
    .response = nullptr
};

[[gnu::used, gnu::section(".limine_requests")]]
static volatile limine_memmap_request memMapRequest = {
    .id = LIMINE_MEMMAP_REQUEST_ID,
    .revision = 0,
    .response = nullptr
};

[[gnu::used, gnu::section(".limine_requests")]]
static volatile limine_hhdm_request hhdmRequest = {
    .id = LIMINE_HHDM_REQUEST_ID,
    .revision = 0,
    .response = nullptr
};

[[gnu::used, gnu::section(".limine_requests_end")]]
static volatile uint64_t requestEnd[] = LIMINE_REQUESTS_END_MARKER;

extern void (*__init_array_start[])();
extern void (*__init_array_end[])();
extern void (*__ctors_start[])();
extern void (*__ctors_end[])();

// ------------------------------------------------------------------------
//                                Kernel Entry
// ------------------------------------------------------------------------

extern "C" void KernelEntry() {
    if (!LIMINE_BASE_REVISION_SUPPORTED(baseRevision)) Stop();

    for (auto ctor = __init_array_start; ctor != __init_array_end; ++ctor)
        (*ctor)();

    // Older toolchains store constructors in reverse order.
    for (auto ctor = __ctors_end; ctor != __ctors_start;)
        (*--ctor)();

    // Initalize serial com
    InitCom();

    Allocator allocator{ memMapRequest.response, hhdmRequest.response };

    auto bla = (volatile uint64_t*)allocator.PhysicalPageVirtual(allocator.AllocatePhysicalPage());
    ComWriteAddress((uint64_t)bla);

    *bla = 0x77777;
    ComWriteAddress(*bla);

    Screen screen{ framebufferRequest.response };

    Stop();
}
