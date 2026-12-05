#include <xinu.h>

#include "stdio.h"


uint32 globaltime = 0;

RaceState globalRaceState = RACE_IDLE;
TimingLayout globalTimingLayout = {
    .metersFromZero = 0,
    .trackSizeMeters = 0,
    .nleds = 0
};

RaceSettings globalRaceSettings = {
    .paceUSPerMeter = 0,
    .raceDistanceMeters = 0,
    .T_start = 0
};


uint32 getlocaltime() {
    return clkmsec;
}

// 25 LEDS per section, so each processor tracks their own 25.

void turnOnLed(uint32 led) {
    globalTimingLayout.nleds = NLEDS;
    printf("Led %d is on\n", led);
}


void turnOffLed(uint32 led) {
    printf("Led %d is off\n", led);
}
