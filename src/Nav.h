#pragma once
#include "MotorController.h"
#include "MissionControl.h"

struct Nav {
	inline static long step = 0;
	inline static boolean siteUp = false;

	inline static void doStep() {
		// Determine to turn Up or Down
		if (step == 0) {
			Enes100.println("Determining starting location(s)...");
			if (Position::x < 1.0f) {
				siteUp = true;
			} else {
				siteUp = false;
			}
			if (siteUp) {
				Enes100.println("Site is up");
			} else {
				Enes100.println("Site is down");
			}
			step++;
			return;
		}

		// Turn to site
		if (step == 1) {
			Enes100.println("Turning to site...");
			float angle = siteUp ? PI/2 : -PI/2;
			if (MotorController::turnTo(angle)) {
				step++;
			}
			return;
		}

		// Go to site
		if (step == 2) {
			Enes100.println("Traveling to site...");
			// Travel forward so and so meters
			if (siteUp) {
				if (MotorController::forwardTo(Position::x, 1.5f, 0.2f)) { // Keeps pos x constant
					step++;
				}
			} else {
				if (MotorController::forwardTo(Position::x, 0.5f, 0.2f)) {
					step++;
				}
			}
			return;
		}

		// Wait for site mission completion
		if (step == 3) {
			Enes100.println("Waiting for mission completion...");
			if (!MissionControl::isComplete) {
				// Do mission
				MissionControl::doStep();
			} else {
				// Complete
				step++;
			}
			return;
		}

		// Backup from site
		if (step == 4) {
			Enes100.println("Backing up from site...");
			if (MotorController::backToMid(0.2f)) {
				step++;
			}
			return;
		}

		// Turn to obstacles
		if (step == 5) {
			Enes100.println("Turning to obstacles...");
			if (MotorController::turnTo(0)) {
				step++;
			}
			return;
		}

		// Check obstacle 1, 2, 3
		// Forward
		// Check obstacle 1, 2, 3
		// Forward

		// Go to log center
		// Face log
		//
		// FORWARD FORWARD FORWARD
	}
};
