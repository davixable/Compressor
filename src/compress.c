#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "compress.h"
#include "frequency.h"

void compress(const char *input_filename, const unsigned char *source, size_t length,
              int *occurances, char map[MAX_SYMBOLS][MAX_SYMBOLS]){
    // Il file di input deve terminare con ".txt"
    size_t name_len = strlen(input_filename);
    const char *ext = ".txt";
    size_t ext_len = strlen(ext);

    if(name_len <= ext_len || strcmp(input_filename + name_len - ext_len, ext) != 0){
        fprintf(stderr, "Errore: il file di input deve avere estensione .txt\n");
        exit(EXIT_FAILURE);
    }

    // Sostituiamo ".txt" con ".compressed"
    char output_filename[1024];
    int n = snprintf(output_filename, sizeof(output_filename), "%.*s.compressed",
                     (int)(name_len - ext_len), input_filename);
    if(n < 0 || (size_t)n >= sizeof(output_filename)){
        fprintf(stderr, "Errore: nome del file troppo lungo.\n");
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen(output_filename, "wb");
    if(!output_file){
        fprintf(stderr, "Couldn't create output file.\n");
        exit(EXIT_FAILURE);
    }

    /* Header del file compresso.
       Salviamo sia la lunghezza del testo originale che
       le frequenze, in modo da poter succesivamente decomprimere
       il file ricostruendo l'albero di Huffman.
       Usiamo tipi a dimensione fissa per non dipendere da sizeof(size_t)/sizeof(int).
    */
    uint64_t original_length = (uint64_t)length;
    fwrite(&original_length, sizeof(uint64_t), 1, output_file);

    uint32_t freq[MAX_SYMBOLS];
    for(int i = 0; i < MAX_SYMBOLS; i++){
        freq[i] = (uint32_t)occurances[i];
    }
    fwrite(freq, sizeof(uint32_t), MAX_SYMBOLS, output_file);

    // Compressione del file usando un buffer di 8 bit
    unsigned char buffer = 0;
    int bit_count = 0;

    for (size_t i = 0; i < length; i++) {
        unsigned char c = source[i];
        char *code = map[c];                                // accedo alla stringa binaria associata al carattere

        for (int j = 0; code[j] != '\0'; j++) {
            buffer = buffer << 1;                           // facciamo spazio spostando tutto a sinistra di 1 bit
            if (code[j] == '1') {
                buffer = buffer | 1;                        // accendiamo l'ultimo bit più a destra
            }

            bit_count++;

            if (bit_count == 8) {                           // se il byte è pieno, possiamo scriverlo su file
                fwrite(&buffer, sizeof(unsigned char), 1, output_file);
                buffer = 0;
                bit_count = 0;
            }
        }
    }

    // Padding degli ultimi bit rimasti in sospeso
    if (bit_count > 0) {
        buffer = buffer << (8 - bit_count);
        fwrite(&buffer, sizeof(unsigned char), 1, output_file);
    }

    if (fclose(output_file) != 0) {
        fprintf(stderr, "Errore in scrittura del file compresso.\n");
        exit(EXIT_FAILURE);
    }
    printf("File compresso salvato con successo in: %s\n", output_filename);

    // L'entropia va calcolata prima di riutilizzare l'array delle occorrenze
    double input_entropy = getEntropy(occurances);
    double output_entropy = getEntropy(get_file_occurrences(output_filename, occurances, HUFFMAN_HEADER_SIZE));

    printf("Entropia del file originale: %.2f\n", input_entropy);
    printf("Entropia del file compresso: %.2f\n", output_entropy);
}
