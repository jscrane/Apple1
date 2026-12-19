#pragma once

#include <serial_dsp.h>

class terminal_dsp: public serial_dsp {
public:
	terminal_dsp(Print &p): _p(p) {}

	void status(const char *);
	void write(uint8_t);

private:
	Print &_p;
};
