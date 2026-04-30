#ifndef IO_H
#define IO_H

#include "waveform.h"

// Load samples from a CSV file into the array
// Returns the number of samples loaded, or -1 if something went wrong
int load_csv(char *filename, struct WaveformSample *samples);

#endif
