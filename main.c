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
        // loading failed, free the memory and exit
        free(samples);
        return 1;
    }

    printf("Loaded %d samples successfully\n", n);

    // Don't forget to free the memory we got from malloc!
    free(samples);

    return 0;
}
