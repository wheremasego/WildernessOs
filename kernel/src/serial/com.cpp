#include "com.h"

// https://wiki.osdev.org/Serial_Ports#Programming_the_Serial_Ports
void InitCom() {
	// Open baud rate setting
	ComOut(0x3FB, 0x80);

	// Set low divisor bits
	ComOut(0x3F8, 0x01);

	// Set high divisor bits
	ComOut(0x3F9, 0x00);

	// Set byte format
	// This also clears DLAB
	ComOut(0x3FB, 0x03);

	// Disable interrupts
	ComOut(0x3F9, 0x00);
}

void ComWriteChar(char ch) {
	// Wait for buffer to become empty
	while ((ComIn(0x3FD) & (1u << 5)) == 0) {}

	ComOut(0x3F8, ch);
}

void ComWriteLine(const char* text) {
	for (int i{ 0 }; text[i] != '\0'; i++) {
		ComWriteChar(text[i]);
	}

	ComWriteChar('\r');
	ComWriteChar('\n');
}

void ComWriteAddress(uint64_t address) {
	const char* digits = "0123456789ABCDEF";

	ComWriteChar('0');
	ComWriteChar('x');

	for (int shift = 60; shift >= 0; shift -= 4) {
		auto digit = (address >> shift) & 0xF;

		ComWriteChar(digits[digit]);
	}
	ComWriteChar('\n');
}

