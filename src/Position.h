#pragma once
#include <Enes100.h>
#include "Queue.h"

struct Position {
	inline static Queue xArr, yArr, angleArr;

	inline static float x = 0.0f;
	inline static float y = 0.0f;
	inline static float angle = 0.0f;

	inline static void init(int room) {
		// Connect Enes100
		Enes100.begin("Smokey", FIRE, 126, room);
		Enes100.println("Smokey waiting for connection...");
		while (!Enes100.isConnected()) {}
		Enes100.println("Smokey connected!");
	}

	inline static void update() {
		x = Enes100.getX();
		y = Enes100.getY();
		angle = Enes100.getTheta();

// 		xArr.add(gotX);
// 		yArr.add(gotY);
// 		angleArr.add(gotAngle);
//
// 		x = xArr.average();
// 		y = yArr.average();
// 		angle = angleArr.average();
	}

	inline static void print() {
		Enes100.print("Position: (x: ");
		Enes100.print(x);
		Enes100.print(", y: ");
		Enes100.print(y);
		Enes100.print(") | θ = ");
		Enes100.println(angle);
	}

	static float signedAngleDiff(float target, float current) {
        return atan2(
            sin(target - current),
            cos(target - current)
        );
    }
};
