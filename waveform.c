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


// ============================================================
// Peak to peak = max - min
// ============================================================

double compute_p2p_A(struct WaveformSample *samples, int n) {
    double max = samples[0].phase_A_voltage;
    double min = samples[0].phase_A_voltage;
    int i;
    for (i = 1; i < n; i = i + 1) {
        double v = samples[i].phase_A_voltage;
        if (v > max) {
            max = v;
        }
        if (v < min) {
            min = v;
        }
    }
    return max - min;
}

double compute_p2p_B(struct WaveformSample *samples, int n) {
    double max = samples[0].phase_B_voltage;
    double min = samples[0].phase_B_voltage;
    int i;
    for (i = 1; i < n; i = i + 1) {
        double v = samples[i].phase_B_voltage;
        if (v > max) max = v;
        if (v < min) min = v;
    }
    return max - min;
}

double compute_p2p_C(struct WaveformSample *samples, int n) {
    double max = samples[0].phase_C_voltage;
    double min = samples[0].phase_C_voltage;
    int i;
    for (i = 1; i < n; i = i + 1) {
        double v = samples[i].phase_C_voltage;
        if (v > max) max = v;
        if (v < min) min = v;
    }
    return max - min;
}


// ============================================================
// DC offset (this is just the mean of the samples)
// ============================================================
// For a proper AC signal the mean should be basically zero

double compute_dc_A(struct WaveformSample *samples, int n) {
    double sum = 0.0;
    int i;
    for (i = 0; i < n; i = i + 1) {
        sum = sum + samples[i].phase_A_voltage;
    }
    return sum / n;
}

double compute_dc_B(struct WaveformSample *samples, int n) {
    double sum = 0.0;
    int i;
    for (i = 0; i < n; i = i + 1) {
        sum = sum + samples[i].phase_B_voltage;
    }
    return sum / n;
}

double compute_dc_C(struct WaveformSample *samples, int n) {
    double sum = 0.0;
    int i;
    for (i = 0; i < n; i = i + 1) {
        sum = sum + samples[i].phase_C_voltage;
    }
    return sum / n;
}


// ============================================================
// Variance (and std dev is sqrt of variance, done in main)
// ============================================================
// Variance = mean of squared differences from the mean
// I do two passes: first to get the mean, then squared differences
// I read that the one pass version gives wrong answers sometimes
// so I just went with this

double compute_variance_A(struct WaveformSample *samples, int n) {
    // first pass: work out the mean
    double mean = compute_dc_A(samples, n);
    // second pass: add up (value - mean) squared
    double sum = 0.0;
    int i;
    for (i = 0; i < n; i = i + 1) {
        double diff = samples[i].phase_A_voltage - mean;
        sum = sum + diff * diff;
    }
    return sum / n;
}

double compute_variance_B(struct WaveformSample *samples, int n) {
    double mean = compute_dc_B(samples, n);
    double sum = 0.0;
    int i;
    for (i = 0; i < n; i = i + 1) {
        double diff = samples[i].phase_B_voltage - mean;
        sum = sum + diff * diff;
    }
    return sum / n;
}

double compute_variance_C(struct WaveformSample *samples, int n) {
    double mean = compute_dc_C(samples, n);
    double sum = 0.0;
    int i;
    for (i = 0; i < n; i = i + 1) {
        double diff = samples[i].phase_C_voltage - mean;
        sum = sum + diff * diff;
    }
    return sum / n;
}


// ============================================================
// Count clipping samples (where |v| >= 324.9)
// ============================================================

int count_clipping_A(struct WaveformSample *samples, int n) {
    int count = 0;
    int i;
    for (i = 0; i < n; i = i + 1) {
        double v = samples[i].phase_A_voltage;
        // check absolute value against the limit
        if (v >= CLIP_LIMIT || v <= -CLIP_LIMIT) {
            count = count + 1;
        }
    }
    return count;
}

int count_clipping_B(struct WaveformSample *samples, int n) {
    int count = 0;
    int i;
    for (i = 0; i < n; i = i + 1) {
        double v = samples[i].phase_B_voltage;
        if (v >= CLIP_LIMIT || v <= -CLIP_LIMIT) {
            count = count + 1;
        }
    }
    return count;
}

int count_clipping_C(struct WaveformSample *samples, int n) {
    int count = 0;
    int i;
    for (i = 0; i < n; i = i + 1) {
        double v = samples[i].phase_C_voltage;
        if (v >= CLIP_LIMIT || v <= -CLIP_LIMIT) {
            count = count + 1;
        }
    }
    return count;
}


// ============================================================
// Tolerance check: is the RMS within +/- 10% of nominal?
// ============================================================

int check_tolerance(double rms) {
    double lower = NOMINAL_VOLTAGE - TOLERANCE;
    double upper = NOMINAL_VOLTAGE + TOLERANCE;
    if (rms >= lower && rms <= upper) {
        return 1;  // in tolerance
    } else {
        return 0;  // not in tolerance
    }
}
