#pragma once

struct Clock {
    inline static unsigned long now = 0;

    static void update() {
        now = millis();
    }

    static unsigned long get() {
        return now;
    }

    static bool elapsed(
        unsigned long start,
        unsigned long duration
    ) {
        return now - start >= duration;
    }
};
