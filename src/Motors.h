#pragma once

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

    // Run both sides for a timed burst
    static void burst(
        MotorState left,
        MotorState right,
        unsigned long duration
    ) {
        leftSet(left);
        rightSet(right);

        delay(duration);

        stop();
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
