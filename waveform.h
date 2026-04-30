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

// Bitwise flag values for the status byte
// bit 0 = clipping, bit 1 = out of tolerance, bit 2 = DC offset
#define FLAG_CLIP 1
#define FLAG_TOL 2
#define FLAG_DC 4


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


// Function prototypes

// Compute RMS for each phase (one function per phase because I wrote them
// separately and then it seemed fine to leave them)
double compute_rms_A(struct WaveformSample *samples, int n);
double compute_rms_B(struct WaveformSample *samples, int n);
double compute_rms_C(struct WaveformSample *samples, int n);

// Peak to peak for each phase
double compute_p2p_A(struct WaveformSample *samples, int n);
double compute_p2p_B(struct WaveformSample *samples, int n);
double compute_p2p_C(struct WaveformSample *samples, int n);

// DC offset (mean voltage)
double compute_dc_A(struct WaveformSample *samples, int n);
double compute_dc_B(struct WaveformSample *samples, int n);
double compute_dc_C(struct WaveformSample *samples, int n);

// Variance and standard deviation (Merit extension)
double compute_variance_A(struct WaveformSample *samples, int n);
double compute_variance_B(struct WaveformSample *samples, int n);
double compute_variance_C(struct WaveformSample *samples, int n);

// Count clipping events
int count_clipping_A(struct WaveformSample *samples, int n);
int count_clipping_B(struct WaveformSample *samples, int n);
int count_clipping_C(struct WaveformSample *samples, int n);

// Check if rms is within tolerance
int check_tolerance(double rms);

// Work out status flags byte (Distinction extension)
unsigned char get_status_flags(int clips, int in_tol, double dc);

// Sort an array of doubles by absolute value, biggest first (Distinction)
void bubble_sort_by_abs(double *arr, int n);

#endif
