
#pragma once

#include "Clock.h"

struct Motors {
    struct PinPair {
        int pos;
        int neg;
    };

    enum MotorState {
        STOP,
        FORWARD,
        REVERSE
    };

    inline static PinPair TL, TR, BL, BR;

    inline static MotorState leftState = STOP;
    inline static MotorState rightState = STOP;

    inline static bool bursting = false;
    inline static bool burstComplete = false;

    inline static unsigned long burstStart = 0;
    inline static unsigned long burstDuration = 0;

    static void init(
        PinPair TL,
        PinPair TR,
        PinPair BL,
        PinPair BR
    ) {
        Motors::TL = TL;
        Motors::TR = TR;
        Motors::BL = BL;
        Motors::BR = BR;

        pinMode(TL.pos, OUTPUT);
        pinMode(TL.neg, OUTPUT);
        pinMode(TR.pos, OUTPUT);
        pinMode(TR.neg, OUTPUT);
        pinMode(BL.pos, OUTPUT);
        pinMode(BL.neg, OUTPUT);
        pinMode(BR.pos, OUTPUT);
        pinMode(BR.neg, OUTPUT);

        stop();
    }

    static void rightSet(MotorState dir) {
        rightState = dir;
        apply();
    }

    static void leftSet(MotorState dir) {
        leftState = dir;
        apply();
    }

    static void stop() {
        leftState = STOP;
        rightState = STOP;
        apply();
    }

    static void burst(
        MotorState left,
        MotorState right,
        unsigned long duration
    ) {
        if (bursting) return;

        leftState = left;
        rightState = right;
        apply();

        burstStart = Clock::now;
        burstDuration = duration;

        bursting = true;
        burstComplete = false;
    }

    static void update() {
        if (bursting &&
            Clock::elapsed(burstStart, burstDuration)) {

            bursting = false;
            burstComplete = true;
            stop();
        }
    }

    static void cancelBurst() {
        bursting = false;
        stop();
    }

    static bool finishedBurst() {
        if (burstComplete) {
            burstComplete = false;
            return true;
        }

        return false;
    }

private:

    static void apply() {
        drive(TL, leftState);
        drive(BL, leftState);

        drive(TR, rightState);
        drive(BR, rightState);
    }

    static void drive(
        const PinPair& motor,
        MotorState dir
    ) {
        switch (dir) {
            case FORWARD:
                digitalWrite(motor.pos, HIGH);
                digitalWrite(motor.neg, LOW);
                break;

            case REVERSE:
                digitalWrite(motor.pos, LOW);
                digitalWrite(motor.neg, HIGH);
                break;

            case STOP:
                digitalWrite(motor.pos, LOW);
                digitalWrite(motor.neg, LOW);
                break;
        }
    }
};
