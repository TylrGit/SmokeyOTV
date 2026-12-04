#include <Enes100.h>

#include "src/Clock.h"
#include "src/Position.h"
#include "src/SensorController.h"
#include "src/Nav.h"
#include "src/Motors.h"

void setup() {
    Position::init(1120);

    Motors::init(
        {A1, A0},
        {A3, A2},
        {5, 4},
        {3, 2}
    );

    SensorController::init(
        -1,
        -1,
        12,
        13
    );
}

void loop() {
	Clock::update();

	// KEEP AFTER
	// if (!Enes100.isVisible()) {
 //        Motors::cancelBurst();
 //        return;
 //    }
	// Position::update(); // KEEP AFTER

    Motors::update(); // Update motor state

    static unsigned long lastStepTime = 0;
    const unsigned long stepInterval = 50;

    if (Clock::elapsed(lastStepTime, stepInterval)) {
        lastStepTime = Clock::now;

        Motors::burst(
            Motors::REVERSE,
            Motors::FORWARD,
            20
        );

        return;

        SensorController::updateDist();
        Nav::doStep();
        Position::print();
    }
}
