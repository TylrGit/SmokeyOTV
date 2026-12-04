#pragma once

struct Queue {
	static constexpr int length = 5;
	int pos = 0;
	bool filled = false;
	float values[length] = {};

	// Return -1.0 if entire array not set
	// Else average
	float average() {
		if (!filled) return -1;

		float sum = 0;

		for (int i = 0; i < length; i++) {
			sum += values[i];
		}

		return sum / length;
	}

	void add(float val) {
		values[pos] = val;
		pos = (pos + 1) % length;
		if (pos == 0) filled = true;
	}
};
