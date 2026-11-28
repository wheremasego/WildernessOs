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
	Allocator(limine_memmap_response* memMapResponse) : memMapResponse_(memMapResponse) {};

private:
	limine_memmap_response* memMapResponse_;
	void* bumpPtr_ = nullptr;
	RangeList rangeList_;

	void ParseMemoryMap() {
		for (uint64_t i{ 0 }; i < memMapResponse_->entry_count; i++) {
			if (rangeList_.count >= MAX_MEMORY_RANGES) break;

			auto& entry = memMapResponse_->entries[i];

			if (entry->type != LIMINE_MEMMAP_USABLE) continue;

			auto& range = rangeList_.ranges[rangeList_.count++];

			range.start = entry->base;
			range.end = entry->base + entry->length;
		}
	}

	void* AllocatePhysicalPage() {
		auto CheckAndAlign = [](void*& in) {
			auto remainder = (uint64_t)in % 4096;

			if (remainder != 0) {
				in = (void*)((uint64_t)in + (4096 - remainder));
			}
		};

		auto CheckInRange = [](void* in, MemoryRange range) { 
			return (uint64_t)in >= range.start and (uint64_t)in < range.end and range.end - (uint64_t)in >= 4096;
		};

		static short currentRange{ 0 };
		if (currentRange >= rangeList_.count) return nullptr;

		if (bumpPtr_ == nullptr) bumpPtr_ = (void*)rangeList_.ranges[currentRange].start;

		CheckAndAlign(bumpPtr_);

		while (!CheckInRange(bumpPtr_, rangeList_.ranges[currentRange])) {
			currentRange++;
			if (currentRange >= rangeList_.count) return nullptr;
			bumpPtr_ = (void*)rangeList_.ranges[currentRange].start;
			CheckAndAlign(bumpPtr_);
		}

		void* page = bumpPtr_;
		
		bumpPtr_ = (void*)((uint64_t)bumpPtr_ + 4096);

		return page;
	}






};

