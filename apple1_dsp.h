#pragma once

#include <serial_dsp.h>

class apple1_dsp: public serial_dsp {
public:
	apple1_dsp(serial_dsp &d): _d(d) {}

	void reset() override { _d.reset(); }
	void status(const char *s) override { _d.status(s); }

	void write(uint8_t b) override {
		switch (b) {
		case '_':		// rubout: delete the previous character
			_d.write(0x08);
			_d.write(' ');
			_d.write(0x08);
			break;
		case 0x0d:		// CR is a newline
			_d.write(0x0d);
			_d.write(0x0a);
			break;
		default:
			if (b >= 0x20 && b < 0x7f)
				_d.write(b);
			break;
		}
	}

private:
	serial_dsp &_d;
};
