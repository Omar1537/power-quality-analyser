#ifndef WAVEFORM_H
#define WAVEFORM_H

#include <stdio.h>

// The maximum number of samples the program can handle
// The coursework says 1000 samples so 2000 gives some spare room
#define MAX_SAMPLES 2000

// Nominal voltage for the grid
#define NOMINAL_VOLTAGE 230.0

// Tolerance is +/- 10% so that's 23V either side
#define TOLERANCE 23.0

// Clipping threshold from the brief
#define CLIP_LIMIT 324.9


// This struct holds one row of the CSV file
// All the fields are doubles because we need the precision
struct WaveformSample {
    double timestamp;
    double phase_A_voltage;
    double phase_B_voltage;
    double phase_C_voltage;
    double line_current;
    double frequency;
    double power_factor;
    double thd_percent;
};


#endif