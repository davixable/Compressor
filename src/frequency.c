#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "mem.h"
#include "frequency.h"


// Funzione che calcola le occorrenze dei byte in un file.
// "offset" permette di saltare i primi N byte (es. l'header).
// Restituisce NULL in caso di errore.
int *get_file_occurrences(const char *filename, int *occurrences, long offset) {
    for(int i = 0; i < NUM_CHARS; i++) {
        occurrences[i] = 0;
    }

    FILE *f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "Errore in apertura del file per l'entropia.\n");
        return NULL;
    }

    if (offset > 0) {
        fseek(f, offset, SEEK_SET);
    }

    int c;
    while ((c = fgetc(f)) != EOF) {
        occurrences[c]++;
    }

    fclose(f);
    return occurrences;
}


int *countCharsOccurences(const unsigned char *source, size_t length){
    int *occurences = (int*) wcalloc(NUM_CHARS, sizeof(int));

    for(size_t i = 0; i < length; i++){
        occurences[source[i]]++;
    }

    return occurences;
}

double getEntropy(const int* occurences){
    if (occurences == NULL) return 0.0;

    long long chars_num = 0;
    for(int i = 0; i < NUM_CHARS; i++){
        chars_num += occurences[i];
    }
    if (chars_num == 0) return 0.0;

    double entropy = 0;
    for(int i = 0; i < NUM_CHARS; i++){
        int entry = occurences[i];
        if (entry != 0 ){
            double char_probability = (double) entry/chars_num;
            entropy += char_probability * log2(char_probability);
        }
    }

    return -entropy;
}
