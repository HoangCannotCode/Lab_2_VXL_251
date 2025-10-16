/*
 * SoftwareTimer.c
 *
 *  Created on: Sep 30, 2025
 *      Author: nguye
 */

#include "SoftwareTimer.h"

int timerFlag1 = 0;
int timerFlag2 = 0;
int timerFlag3 = 0;
int timerFlag4 = 0;
int timerCounter1;
int timerCounter2;
int timerCounter3;
int timerCounter4;

void setTimer1(int duration) {
	timerCounter1 = duration;
	timerFlag1 = 0;
}

void setTimer2(int duration) {
	timerCounter2 = duration;
	timerFlag2 = 0;
}

void setTimer3(int duration) {
	timerCounter3 = duration;
	timerFlag3 = 0;
}

void setTimer4(int duration) {
	timerCounter4 = duration;
	timerFlag4 = 0;
}

void timerRun() {
	if(timerCounter1 <= 0) {
		timerFlag1 = 1;
	} else {
		timerCounter1--;
	}

	if(timerCounter2 <= 0) {
		timerFlag2 = 1;
	} else {
		timerCounter2--;
	}

	if(timerCounter3 <= 0) {
			timerFlag3 = 1;
		} else {
			timerCounter3--;
		}

		if(timerCounter4 <= 0) {
			timerFlag4 = 1;
		} else {
			timerCounter4--;
		}
}
