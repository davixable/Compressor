#ifndef FILE_UTILS_H
#define FILE_UTILS_H
#include <stddef.h>

/* Legge l'intero file in modalità binaria. La dimensione letta viene
 * restituita in *out_size (il buffer può contenere byte '\0'). */
unsigned char *readFromFile(const char *filename, size_t *out_size);

#endif
