#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "waveform.h"
#include "io.h"


int main(int argc, char *argv[]) {

    // Check we got at least one argument
    if (argc < 2) {
        printf("ERROR: you need to give a filename\n");
        printf("Usage: analyser <file.csv>\n");
        return 1;
    }

    char *input_file = argv[1];

    // Allocate memory for the samples array using malloc
    // We ask for MAX_SAMPLES slots of WaveformSample size
    struct WaveformSample *samples = malloc(MAX_SAMPLES * sizeof(struct WaveformSample));
    if (samples == NULL) {
        printf("ERROR: could not allocate memory\n");
        return 1;
    }

    // Load the CSV file
    int n = load_csv(input_file, samples);
    if (n < 0) {
        free(samples);
        return 1;
    }

    // Compute RMS voltage for each phase
    double rms_A = compute_rms_A(samples, n);
    double rms_B = compute_rms_B(samples, n);
    double rms_C = compute_rms_C(samples, n);

    printf("\nRMS voltage results:\n");
    printf("  Phase A: %.4f V\n", rms_A);
    printf("  Phase B: %.4f V\n", rms_B);
    printf("  Phase C: %.4f V\n", rms_C);

    // Don't forget to free the memory we got from malloc!
    free(samples);

    return 0;
}
