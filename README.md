# Reed-Solomon Encoder (GF(256))

This project is a simple implementation of Reed–Solomon encoding over GF(256). It was written as a foundational component for a future QR code generator.

## Overview

Reed–Solomon encoding is an error-correcting code used in many systems, including QR codes. It works by treating data as a polynomial over a finite field and generating additional error correction codewords.

This implementation:
- Builds the generator polynomial dynamically
- Performs encoding using a synthetic division approach
- Outputs the original data followed by error correction bytes

## Features

- GF(256) arithmetic using log/antilog tables
- Generator polynomial construction
- Systematic encoding (data + ECC)
- Simple command-line interface
- No external dependencies

## Usage

### Build

Compile with your preferred C compiler:

```bash
gcc -o reed_solomon main.c
```

### Run

```bash
./reed_solomon <codeword_len> <string>
```

### Example

```bash
./reed_solomon 10 abc
```

Output:

```text
61 62 63 07 85 CB 7F 5B 05 4E
```

- First bytes: ASCII input (`abc`)
- Remaining bytes: Reed–Solomon error correction codewords

## How It Works

1. Input Processing  
   The input string is treated as raw bytes.

2. Generator Polynomial  
   Constructed as:  
   `g(x) = (x - α¹)(x - α²)...(x - αʳ)`  
   Where `r = codeword_len - data_len`

3. Encoding  
   The message is multiplied by `x^r`  
   Synthetic division is used to compute the remainder  
   The remainder becomes the ECC

4. Output  
   Final codeword = `[data | ECC]`

## Notes

- Designed for learning and extension into QR encoding
