# Multi-Compression System in C

A modular compression and decompression project for text files and BMP images.

## Features

- Huffman coding for lossless text compression
- MSB bit-plane compression for lossy 8-bit grayscale BMP compression
- Full bit-plane compression for lossless 8-bit grayscale BMP compression
- Discrete Cosine Transform (DCT) for lossy 24-bit and 32-bit BMP compression
- Shared path handling and compression reporting utilities

## Project structure

```text
MultiCompressionSystem/
├── include/                 Public header files
├── src/                     C implementation files
├── tests/                   Small automated unit tests
├── data/
│   ├── input/
│   │   ├── images/          Sample BMP inputs
│   │   └── text/            Sample text inputs
│   └── output/
│       ├── images/          Generated image results
│       └── text/            Generated text results
├── build/                   Compiled files (ignored by Git)
├── Makefile                 Build and test commands
└── README.md
```

Source files are grouped by responsibility:

- `huffman.c` and `text_compress.c`: text compression
- `bmp_compress.c`: grayscale bit-plane compression
- `color_image.c` and `dct_compress.c`: color image loading and DCT compression
- `path_utils.c`: extension checks, output names, and file-size lookup
- `compression_report.c`: one shared summary report for every algorithm
- `types.c`: file-type detection and shared data types

## Build

Run these commands from the project root:

```bash
make
```

The executable is created at `build/compressor`.

## Run

```bash
make run
```

When the program asks for a filename, use one of the sample paths, such as:

```text
data/input/text/article.txt
data/input/images/lena.bmp
data/input/images/hi.bmp
```

New results are written into `data/output/text` or `data/output/images`, so the input folders remain clean.

## Test

```bash
make test
```

This checks the shared extension and output-path logic. To remove compiled files:

```bash
make clean
```

## Supported formats

| Input | Algorithm | Behavior |
|---|---|---|
| `.txt` | Huffman coding | Lossless |
| 8-bit `.bmp` | Bit-plane slicing | Lossy MSB or lossless full mode |
| 24/32-bit `.bmp` | DCT | Lossy |

## Current limitations

- Only text and BMP inputs are supported.
- The DCT implementation is educational and is not a JPEG encoder.
- The program uses a terminal menu rather than command-line flags or a graphical interface.

## Author

Prottasha Saha Ayoishee<br>
BSSE in Software Engineering, University of Dhaka
