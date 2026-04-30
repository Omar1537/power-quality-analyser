#include "waveform.h"
#include <math.h>
#include <stdlib.h>


// ============================================================
// RMS functions
// ============================================================
// One for each phase. I know this is copy-paste but it works and
// I tried doing it with one function and a phase parameter but
// it got confusing.

double compute_rms_A(struct WaveformSample *samples, int n) {
    double sum = 0.0;
    int i;
    // pointer arithmetic: samples + i points at the i-th sample
    for (i = 0; i < n; i = i + 1) {
        double v = (samples + i)->phase_A_voltage;
        sum = sum + v * v;
    }
    double mean = sum / n;
    return sqrt(mean);
}

double compute_rms_B(struct WaveformSample *samples, int n) {
    double sum = 0.0;
    int i;
    for (i = 0; i < n; i = i + 1) {
        double v = (samples + i)->phase_B_voltage;
        sum = sum + v * v;
    }
    return sqrt(sum / n);
}

double compute_rms_C(struct WaveformSample *samples, int n) {
    double sum = 0.0;
    int i;
    for (i = 0; i < n; i = i + 1) {
        double v = (samples + i)->phase_C_voltage;
        sum = sum + v * v;
    }
    return sqrt(sum / n);
}
