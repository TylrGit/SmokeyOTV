#pragma once

#include "Position.h"
#include "Motors.h"

constexpr float ANGLE_TOL = PI / 36.0f;

constexpr float TURN_BURST_DUR = 8;
constexpr float MOVE_BURST_DUR = 25;

struct MotorController {
    static bool turnTo(float target) {
        float diff = Position::signedAngleDiff(target, Position::angle);

        if (fabs(diff) < ANGLE_TOL) {
            Motors::stop();
            return true;
        }

        if (diff > 0) {
            Motors::burst(Motors::REVERSE, Motors::FORWARD, TURN_BURST_DUR);
        } else {
            Motors::burst(Motors::FORWARD, Motors::REVERSE, TURN_BURST_DUR);
        }

        return false;
    }

    static bool backToMid(float tolerance) {
        const float targetY = 1.0f;

        if (fabs(targetY - Position::y) < tolerance) {
            Motors::stop();
            return true;
        }

        Motors::burst(Motors::REVERSE, Motors::REVERSE, MOVE_BURST_DUR);

        return false;
    }

    static bool forwardTo(float x, float y, float tolerance) {
        if (
            fabs(x - Position::x) < tolerance &&
            fabs(y - Position::y) < tolerance
        ) {
            Motors::stop();
            return true;
        }

        // Move forward since not within range
        Motors::burst(Motors::FORWARD, Motors::FORWARD, MOVE_BURST_DUR);

        return false;
    }
};
