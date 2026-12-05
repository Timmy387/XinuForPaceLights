/* pacelight.h */

#ifndef  PACELIGHT_H
#define	PACELIGHT_H


#define NLEDS 25

extern uint32 globaltime;

typedef enum RaceState {
    RACE_IDLE,
    RACE_CONFIGURED,
    RACE_ARMED,
    RACE_RUNNING,
    RACE_DONE
} RaceState;

extern RaceState globalRaceState;

typedef struct TimingLayout {
    uint32 trackSizeMeters;
    uint32 metersFromZero;
    uint32 nleds;
    int32 ledOffsetsMeters[NLEDS];
} TimingLayout;

extern TimingLayout globalTimingLayout;


typedef struct RaceSettings {
    uint32 T_start;
    uint32 raceDistanceMeters;
    uint32 paceUSPerMeter;
    uint32 raceStartLineMeters;
} RaceSettings;

extern RaceSettings globalRaceSettings;

#endif