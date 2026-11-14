#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "huffman.h"
#include "compress.h"
#include "decompress.h"


// Chiude i file, rimuove l'output parziale e termina con errore
static void fail(FILE *in, FILE *out, const char *output_filename, HuffmanNode *root, const char *msg) {
    fprintf(stderr, "Errore: %s\n", msg);
    if (in) fclose(in);
    if (out) fclose(out);
    if (output_filename) remove(output_filename);
    freeHuffmanTree(root);
    exit(EXIT_FAILURE);
}


void decompress(const char *compressed_filename) {
    // Il file di input deve terminare con ".compressed"
    size_t name_len = strlen(compressed_filename);
    const char *ext = ".compressed";
    size_t ext_len = strlen(ext);

    if (name_len <= ext_len || strcmp(compressed_filename + name_len - ext_len, ext) != 0) {
        fprintf(stderr, "Errore: il file non è stato compresso usando questo programma.\n");
        exit(EXIT_FAILURE);
    }

    // Sostituiamo ".compressed" con ".txt"
    char output_filename[1024];
    int n = snprintf(output_filename, sizeof(output_filename), "%.*s.txt",
                     (int)(name_len - ext_len), compressed_filename);
    if (n < 0 || (size_t)n >= sizeof(output_filename)) {
        fprintf(stderr, "Errore: nome del file troppo lungo.\n");
        exit(EXIT_FAILURE);
    }

    FILE *input_file = fopen(compressed_filename, "rb");
    if (!input_file) {
        fprintf(stderr, "Errore: impossibile aprire %s\n", compressed_filename);
        exit(EXIT_FAILURE);
    }

    // Leggiamo e validiamo l'header PRIMA di creare il file di output
    uint64_t original_length;
    if (fread(&original_length, sizeof(uint64_t), 1, input_file) != 1) {
        fail(input_file, NULL, NULL, NULL, "header troncato.");
    }

    uint32_t freq[MAX_SYMBOLS];
    if (fread(freq, sizeof(uint32_t), MAX_SYMBOLS, input_file) != MAX_SYMBOLS) {
        fail(input_file, NULL, NULL, NULL, "header troncato.");
    }

    // Le frequenze devono sommare alla lunghezza originale
    int occurences[MAX_SYMBOLS];
    uint64_t total = 0;
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        occurences[i] = (int)freq[i];
        total += freq[i];
    }
    if (total != original_length) {
        fail(input_file, NULL, NULL, NULL, "header corrotto (frequenze incoerenti).");
    }

    FILE *output_file = fopen(output_filename, "wb");
    if (!output_file) {
        fail(input_file, NULL, NULL, NULL, "impossibile creare il file di output.");
    }

    // Caso limite: file originale vuoto
    if (original_length == 0) {
        fclose(input_file);
        fclose(output_file);
        printf("File decompresso con successo in: %s\n", output_filename);
        return;
    }

    // Ricostruiamo l'albero di Huffman a partire dalle frequenze lette dall'header.
    // L'algoritmo è deterministico, quindi otteniamo lo stesso albero usato in compressione.
    HuffmanNode *root = buildHuffmanTree(occurences);

    uint64_t written_chars = 0;

    // Caso limite: il file conteneva un solo tipo di carattere ripetuto
    if (isLeaf(root)) {
        for (uint64_t i = 0; i < original_length; i++) {
            fputc(root->character, output_file);
        }
        written_chars = original_length;
    }

    HuffmanNode *current = root;
    int c;

    while (written_chars < original_length && (c = fgetc(input_file)) != EOF) {
        unsigned char buffer = (unsigned char)c;

        /* Estraiamo i bit da sinistra (MSB, indice 7) a destra (LSB, indice 0)
           in quanto in fase di compressione li spostavamo verso sinistra.
        */
        for (int i = 7; i >= 0; i--) {
            int bit = (buffer >> i) & 1;
            current = bit ? current->right : current->left;

            // Nelle foglie troveremo i byte originali
            if (isLeaf(current)) {
                fputc(current->character, output_file); // scriviamo su file
                written_chars++;                        // aggiorniamo il contatore
                current = root;                         // torniamo in cima all'albero per il prossimo carattere

                // Se abbiamo raggiunto la lunghezza originale, ignoriamo i bit di padding
                if (written_chars == original_length) {
                    break;
                }
            }
        }
    }

    if (written_chars < original_length) {
        fail(input_file, output_file, output_filename, root, "dati compressi troncati.");
    }

    fclose(input_file);
    freeHuffmanTree(root);
    if (fclose(output_file) != 0) {
        remove(output_filename);
        fprintf(stderr, "Errore in scrittura del file decompresso.\n");
        exit(EXIT_FAILURE);
    }

    printf("File decompresso con successo in: %s\n", output_filename);
}
