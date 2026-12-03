#pragma once

struct Queue {
	int pos = 0;
	bool filled = false;
	float values[10] = {};

	// Return -1.0 if entire array not set
	// Else average
	float average() {
		if (!filled) return -1;

		float sum = 0;

		for (int i = 0; i < 10; i++) {
			sum += values[i];
		}

		return sum / 10.0;
	}

	void add(float val) {
		values[pos] = val;
		pos = (pos + 1) % 10;
		if (pos == 0) filled = true;
	}
};
