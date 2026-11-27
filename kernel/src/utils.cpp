#include "utils.h"

void Stop() {
    for (;;) {
#if defined(__x86_64__)
        asm volatile ("hlt" ::: "memory");
#elif defined(__aarch64__) || defined(__riscv)
        asm volatile ("wfi" ::: "memory");
#elif defined(__loongarch64__)
        asm volatile ("idle 0" ::: "memory");
#endif
    }
}
