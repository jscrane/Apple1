#pragma once

#include <machine.h>
#include "text_dsp.h"

// Apple-1 text screen: 24x40, blinking '@' cursor, rubout and CR-is-newline
class apple1_text_dsp: public text_dsp<24, 40> {
	enum { CURSOR_BLINK = 500000 };
public:
	apple1_text_dsp(Display &d, uint16_t fg, uint16_t bg, orientation_t o): text_dsp(d, fg, bg, o) {}

	void reset() override {
		text_dsp::reset();
		if (_timer < 0)
			_timer = _machine->interval_timer(CURSOR_BLINK, [this]() {
				static int tick = 0;
				tick = (tick + 1) % 3;
				cursor(tick < 2);
			});
	}

	void write(uint8_t b) override {
		switch (b) {
		case '_':		// rubout: delete the previous character
			text_dsp::write(0x08);
			text_dsp::write(' ');
			text_dsp::write(0x08);
			break;
		case 0x0d:		// CR is a newline
			text_dsp::write(0x0d);
			text_dsp::write(0x0a);
			break;
		default:
			if (b >= 0x20 && b < 0x7f)
				text_dsp::write(b);
			break;
		}
	}

protected:
	void draw_cursor(unsigned i, unsigned j) override { put('@', i, j, false); }

private:
	int8_t _timer = -1;
};
