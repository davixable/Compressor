#ifndef COMPRESS_H
#define COMPRESS_H
#include <stddef.h>
#define MAX_SYMBOLS 256

/* Formato del file .compressed (header a dimensione fissa, indipendente
 * dalla piattaforma per quanto riguarda le dimensioni dei campi):
 *
 *   [8 byte]        lunghezza originale (uint64_t)
 *   [256 x 4 byte]  frequenze dei byte (uint32_t)
 *   [...]           bit compressi, MSB first, ultimo byte con padding a 0
 */
#define HUFFMAN_HEADER_SIZE (8 + MAX_SYMBOLS * 4)

void compress(const char *input_filename, const unsigned char *source, size_t length,
              int *occurances, char map[MAX_SYMBOLS][MAX_SYMBOLS]);

#endif
