#include <stdio.h>
#include <stdlib.h>
#include "mem.h"
#include "file_utils.h"

/* Il file viene aperto in modalità binaria per evitare conversioni \r\n
 * e la dimensione viene restituita come parametro di output, così non
 * serve strlen() e anche i byte '\0' vengono gestiti: compressione 100% lossless.
 */
unsigned char *readFromFile(const char *filename, size_t *out_size) {
    FILE *fp = fopen(filename, "rb");
    if(fp == NULL){
        fprintf(stderr, "File %s not found.\n", filename);
        exit(EXIT_FAILURE);
    }

    /* Move the file pointer to the very end of the file */
    if(fseek(fp, 0, SEEK_END) != 0) {
        fprintf(stderr, "Error: Cannot seek in file '%s'.\n", filename);
        fclose(fp);
        exit(EXIT_FAILURE);
    }

    long size = ftell(fp);
    if(size < 0){
        fprintf(stderr, "Error: Cannot determine size of '%s'.\n", filename);
        fclose(fp);
        exit(EXIT_FAILURE);
    }
    rewind(fp);

    unsigned char *buffer = wmalloc((size_t)size + 1);

    size_t read = fread(buffer, 1, (size_t)size, fp);
    if(read != (size_t)size){
        fprintf(stderr, "Error: Cannot read file '%s'.\n", filename);
        free(buffer);
        fclose(fp);
        exit(EXIT_FAILURE);
    }
    buffer[size] = '\0';
    fclose(fp);

    *out_size = read;
    return buffer;
}
