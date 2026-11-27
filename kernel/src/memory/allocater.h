#include <limine.h>

#include "stdint.h"

class Allocater {
public:
	Allocater(limine_memmap_response* memMapResponse) : memMapResponse_(memMapResponse) {};

private:
	limine_memmap_response* memMapResponse_;


	uint64_t AllocatePage() {
	

	}
};

