#pragma once

#include <machine.h>
#include "text_dsp.h"

// Apple-1 text screen: 24x40, blinking '@' cursor (wrap it in an apple1_dsp)
class apple1_text_dsp: public text_dsp<24, 40> {
	enum { CURSOR_BLINK = 500000 };
public:
	apple1_text_dsp(Display &d, uint16_t fg, uint16_t bg, orientation_t o): text_dsp(d, fg, bg, o) {}

	void reset() override {
		text_dsp::reset();
		_machine->interval_timer(CURSOR_BLINK, [this]() {
			static int tick = 0;
			tick = (tick + 1) % 3;
			cursor(tick < 2);
		});
	}

protected:
	void draw_cursor(unsigned i, unsigned j) override { put('@', i, j, false); }
};
