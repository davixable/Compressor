# Huffman Text File Compressor

A C implementation of Huffman coding for file compression. This utility analyzes character frequencies in a text file and generates optimal binary codes to reduce file size.

## Features

- **Huffman Encoding**: Builds an optimal prefix-free code using Huffman tree algorithm
- **Entropy Calculation**: Computes Shannon entropy to measure compression efficiency
- **Modular Design**: Organized into reusable components for compression, file I/O, and frequency analysis

## Project Structure

```
src/
├── main.c            # Entry point and CLI interface
├── compress.c/h      # Compression logic, file writing and file format
├── decompress.c/h    # Decompression (-decode)
├── huffman.c/h       # Huffman tree construction and encoding
├── frequency.c/h     # Character frequency analysis
├── file_utils.c/h    # File reading utilities
└── mem.c/h           # Memory management utilities
tests/                # Test directory (placeholder)
```

## Building

Compile with:
```bash
gcc -Wall -Wextra src/*.c -o huffman -lm
```

## Usage

Compress a file (`name.txt` -> `name.compressed`):
```bash
./huffman <filename>.txt
```

Decompress a file (`name.compressed` -> `name.txt`, overwrites it if it exists):
```bash
./huffman <filename>.compressed -decode
```

## Algorithm

1. Read input file and count character frequencies
2. Build a min-heap-based Huffman tree from frequencies
3. Generate optimal binary codes for each character
4. Write compressed file with header (frequencies) and compressed data
5. On `-decode`, rebuild the same tree from the stored frequencies and walk it bit by bit

## File Format

| Size | Content |
|------|---------|
| 8 bytes | original length (`uint64_t`) |
| 256 x 4 bytes | byte frequencies (`uint32_t`) |
| rest | Huffman bitstream, MSB first, last byte zero-padded |

## Notes

- Files are read in binary mode, so compression is fully lossless (CRLF and `\0` bytes included)
- Supports all 256 byte values (0-255), empty files and single-symbol files
- The header is fixed at 1032 bytes, so very small files get bigger once compressed
