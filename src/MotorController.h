
#pragma once

#include "Position.h"
#include "Motors.h"

constexpr float ANGLE_TOL = PI / 36.0f;

constexpr float FAST_TURN_CUTOFF = PI / 3.0f; // 60 degrees

constexpr unsigned long TURN_BURST_DUR_MIN = 8; // Slow, precise turn (12ms)
constexpr unsigned long TURN_BURST_DUR_MAX = 24; // Fast turn (200ms TEST) 20ms before

constexpr unsigned long MOVE_BURST_DUR = 30;

struct MotorController {

    static bool turnTo(float target) {
        float diff = Position::signedAngleDiff(target, Position::angle);
        float absDiff = fabs(diff);

        if (absDiff < ANGLE_TOL) {
            Motors::cancelBurst();
            return true;
        }

        if (Motors::bursting) return false;
        if (Motors::finishedBurst()) return false;

        // Scale burst duration based on angular difference.
        unsigned long burstDuration;

        if (absDiff >= FAST_TURN_CUTOFF) {
            burstDuration = TURN_BURST_DUR_MAX;
        } else {
            float ratio = absDiff / FAST_TURN_CUTOFF;

            burstDuration = TURN_BURST_DUR_MIN +
                (TURN_BURST_DUR_MAX - TURN_BURST_DUR_MIN) * ratio;
        }

        // Select turning direction.
        if (diff > 0) {
            Motors::burst(
                Motors::REVERSE,
                Motors::FORWARD,
                burstDuration
            );
        } else {
            Motors::burst(
                Motors::FORWARD,
                Motors::REVERSE,
                burstDuration
            );
        }

        return false;
    }

    static bool backToMid(float tolerance) {
        const float targetY = 1.0f;

        if (fabs(targetY - Position::y) < tolerance) {
            Motors::cancelBurst();
            return true;
        }

        if (Motors::bursting) return false;
        if (Motors::finishedBurst()) return false;

        Motors::burst(
            Motors::REVERSE,
            Motors::REVERSE,
            MOVE_BURST_DUR
        );

        return false;
    }

    static bool forwardTo(float x, float y, float tolerance) {
        if (
            fabs(x - Position::x) < tolerance &&
            fabs(y - Position::y) < tolerance
        ) {
            Motors::cancelBurst();
            return true;
        }

        if (Motors::bursting) return false;
        if (Motors::finishedBurst()) return false;

        Motors::burst(
            Motors::FORWARD,
            Motors::FORWARD,
            MOVE_BURST_DUR
        );

        return false;
    }
};
