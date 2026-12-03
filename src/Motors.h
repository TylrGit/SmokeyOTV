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

        pinMode(Motors::TL.pos, OUTPUT);
        pinMode(Motors::TL.neg, OUTPUT);
        pinMode(Motors::TR.pos, OUTPUT);
        pinMode(Motors::TR.neg, OUTPUT);
        pinMode(Motors::BL.pos, OUTPUT);
        pinMode(Motors::BL.neg, OUTPUT);
        pinMode(Motors::BR.pos, OUTPUT);
        pinMode(Motors::BR.neg, OUTPUT);

        stop();
    }

    static void rightSet(MotorState dir) {
        switch (dir) {
            case FORWARD:
                digitalWrite(TR.pos, HIGH);
                digitalWrite(TR.neg, LOW);

                digitalWrite(BR.pos, HIGH);
                digitalWrite(BR.neg, LOW);
                break;

            case REVERSE:
                digitalWrite(TR.pos, LOW);
                digitalWrite(TR.neg, HIGH);

                digitalWrite(BR.pos, LOW);
                digitalWrite(BR.neg, HIGH);
                break;

            case STOP:
                digitalWrite(TR.pos, LOW);
                digitalWrite(TR.neg, LOW);

                digitalWrite(BR.pos, LOW);
                digitalWrite(BR.neg, LOW);
                break;
        }
    }

    static void leftSet(MotorState dir) {
        switch (dir) {
            case FORWARD:
                digitalWrite(TL.pos, HIGH);
                digitalWrite(TL.neg, LOW);

                digitalWrite(BL.pos, HIGH);
                digitalWrite(BL.neg, LOW);
                break;

            case REVERSE:
                digitalWrite(TL.pos, LOW);
                digitalWrite(TL.neg, HIGH);

                digitalWrite(BL.pos, LOW);
                digitalWrite(BL.neg, HIGH);
                break;

            case STOP:
                digitalWrite(TL.pos, LOW);
                digitalWrite(TL.neg, LOW);

                digitalWrite(BL.pos, LOW);
                digitalWrite(BL.neg, LOW);
                break;
        }
    }

    static void stop() {
        rightSet(STOP);
        leftSet(STOP);
    }
};
