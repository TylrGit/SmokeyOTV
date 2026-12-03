#pragma once
#include "Position.h"
#include "Motors.h"

constexpr float ANGLE_TOL = PI / 36.0f;  // 5 degrees

struct MotorController {

	// Turns to target angle, returns true when done
	static bool turnTo(float target) {
	    float diff = Position::signedAngleDiff(target, Position::angle);

	    if (fabs(diff) < ANGLE_TOL) {
	        Motors::stop();
	        return true;
	    }

	    if (diff > 0) {
	        Motors::rightSet(Motors::FORWARD);
	        Motors::leftSet(Motors::REVERSE);
	    } else {
	        Motors::rightSet(Motors::REVERSE);
	        Motors::leftSet(Motors::FORWARD);
	    }

	    return false;
	}

    // Backs up from site, returns true when done
    static bool backToMid(float tolerance) {
        const float targetY = 1.0f;

        if (fabs(targetY - Position::y) >= tolerance) {
            Motors::rightSet(Motors::REVERSE);
            Motors::leftSet(Motors::REVERSE);
            return false;
        }

        Motors::stop();
        return true;
    }

    static bool forwardTo(float x, float y, float tolerance) {
        const float targetX = x;
        const float targetY = y;

        if (fabs(targetX - Position::x) >= tolerance || fabs(targetY - Position::y) >= tolerance) {
            Motors::rightSet(Motors::FORWARD);
            Motors::leftSet(Motors::FORWARD);
            return false;
        }

        Motors::stop();
        return true;
    }
};
