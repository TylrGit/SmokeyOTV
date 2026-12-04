#include <Enes100.h>
#include "src/Position.h"
#include "src/SensorController.h"
#include "src/Nav.h"
#include "src/Motors.h"

void setup() {
	Position::init(1120); // Chiu Room: 1116 // Next door: 1120
	Motors::init(
		{A1, A0}, // TL
		{A3, A2}, // TR
		{5, 4}, // BL
		{3, 2} // BR
	);

	SensorController::init(
		-1, // SwitchL_C
		-1, // SwitchR_C
		12, // Echo
		13  // Trig
	);
	// Serial.begin(9600);
}

void loop() {
	if (!Enes100.isVisible()) {
		Motors::stop();
		Enes100.println("OTV not visible.");
		return;
	}

	Motors::update();
	Position::update();
	/*
	 * Navigation & Mission Sequence
	 */
	static unsigned long lastStepTime = 0;
	const unsigned long stepInterval = 50;

	if (millis() - lastStepTime >= stepInterval) {
		lastStepTime = millis();
		SensorController::updateDist();
		Nav::doStep();
		Position::print();
	}
}

// if (Position::xArr.filled) {
