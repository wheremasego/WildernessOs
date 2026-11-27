#include "stdint.h"

extern "C" {
	unsigned char ComIn(unsigned short port);
	void ComOut(unsigned short port, unsigned char);
}

void InitCom();
void ComWriteChar(char ch);
void ComWriteLine(const char* text);
void ComWriteAddress(uint64_t address);
