#include <limine.h>

#include "stdint.h"

#define MAX_MEMORY_RANGES 256

struct MemoryRange {
	uint64_t start{ 0 };
	uint64_t end{ 0 };
};

struct RangeList {
	MemoryRange ranges[MAX_MEMORY_RANGES];
	uint64_t count{ 0 };
};

class Allocator {
public:
	Allocator(limine_memmap_response* memMapResponse, limine_hhdm_response* hhdmResposne);
	void* AllocatePhysicalPage();
	void* PhysicalPageVirtual(void* page);

private:
	limine_memmap_response* memMapResponse_;
	limine_hhdm_response* hhdmResposne_;
	void* bumpPtr_{ nullptr };
	RangeList rangeList_;

	void ParseMemoryMap();
};