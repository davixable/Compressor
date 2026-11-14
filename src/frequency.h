#ifndef FREQUENCY_H
#define FREQUENCY_H
#include <stddef.h>
#define NUM_CHARS 256

int *countCharsOccurences(const unsigned char *source, size_t length);
int *get_file_occurrences(const char *filename, int *occurrences, long offset);
double getEntropy(const int *occurences);

#endif
