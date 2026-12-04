#pragma once

#include <Enes100.h>
#include <Servo.h>
#include "SensorController.h"
// #include "FlameSensor.h"

struct MissionControl {
	inline static bool isComplete = false;
	inline static int step = 0;

	struct ServoController {
		inline static unsigned int pinL = 0, pinR = 0;
		inline static Servo servoL, servoR;

		static void init(int pinL, int pinR) {
			servoL.write(0);
			servoR.write(0);
			servoL.attach(pinL);
			servoR.attach(pinR);
		}

		static void setAngle(int angle) {
	        servoL.write(angle);
	        servoR.write(180 - angle);
	    }

		static void flap(int delayTime) {
			setAngle(10);
			delay(50);
			setAngle(170);
			delay(50);
		}

	};

	// MAIN LOOP BLOCKING
	static void extinguish() {
		// Servo up and down twice (2s each)
		ServoController::flap(2000);
		ServoController::flap(2000);
	}

	/*
	 * Syntax:
	 * - Enes100.mission(TOPOGRAPHY, TOP_A);
	 * - Enes100.mission(TOPOGRAPHY, TOP_B);
	 * - Enes100.mission(TOPOGRAPHY, TOP_C);
	 */
	static void missionOrientation(int orientation) {
		Enes100.mission(TOPOGRAPHY, orientation);
	}

	/*
	 * Syntax: Enes100.mission(NUM_CANDLES, i); i is an integer (1, 2, 3, 4, 5)
	 */
	// static void missionFlames() {
	// 	Enes100.mission(NUM_CANDLES, FlameSensor::getCandlesLit(CANDLE_TEMP_THRESHOLD));
	// }

	/*
	 * Step by step mission
	 */
	inline static void doStep() {
		if (isComplete) return;

		// Read limit switch
		if (step == 0) {
			// Remove - for testing
			Enes100.println("Limit switch skipping...");
			step++;

			int orientation = SensorController::getOrientation();
			if (orientation == -1) return;
			missionOrientation(orientation);
			return;
		}

		// Extinguish
		if (step == 1) {
			// Remove - for testing
			Enes100.println("Extinguish skipping...");
			step++;

			extinguish();
			step++;
			return;
		}

		// Flame detection
		if (step == 2) {
			Enes100.println("Flame detection skipping...");
			step++;

			return;
		}

		// Mission complete
		if (step == 3) {
			Enes100.println("Mission site complete!");
			isComplete = true;
			// No step++ here
			return;
		}
	}
};
