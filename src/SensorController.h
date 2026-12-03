#pragma once
#include <Enes100.h>

struct SensorController {
	inline static int SwitchL_C = 0; // C
	inline static int SwitchR_C = 0; // C

	inline static int Dist_Echo = 0;
	inline static int Dist_Trig = 0;

	inline static float distance = 0.0;
	constexpr static float obstacleThreshold = 20.0f;

	static void init(int l, int r, int echo, int trig) {
		SwitchL_C = l;
		SwitchR_C = r;
		Dist_Echo = echo;
		Dist_Trig = trig;
	    pinMode(SwitchL_C, INPUT_PULLUP);
	    pinMode(SwitchR_C, INPUT_PULLUP);
	    pinMode(Dist_Echo, INPUT);
		digitalWrite(Dist_Trig, LOW); // Prewrite
	    pinMode(Dist_Trig, OUTPUT);
	}

	/*
	 *  HC-SR04 code from:
	 *  https://projecthub.arduino.cc/Isaac100/getting-started-with-the-hc-sr04-ultrasonic-sensor-7cabe1
	 */
	static void updateDist() {
		// 10 microsecond pulse to vOut (Trig pin)
		digitalWrite(Dist_Trig, LOW);
		delayMicroseconds(2);
		digitalWrite(Dist_Trig, HIGH);
		delayMicroseconds(10);
		digitalWrite(Dist_Trig, LOW);

		double duration = pulseIn(Dist_Echo, HIGH); // Read
		distance = duration * (0.0343 / 2); // Convert time to distance (cm)
	}

	static int getOrientation() {
		bool leftOn = digitalRead(SwitchL_C) == LOW;
		bool rightOn = digitalRead(SwitchR_C) == LOW;

		if (leftOn && !rightOn) return TOP_A;
		if (!leftOn && !rightOn) return TOP_B;
		if (leftOn && rightOn) return TOP_C;

		return -1;
	}

	static bool isObstacle() {
		return distance < obstacleThreshold;
	}
};
