# LSB Image Steganography using C

## 1. Project Overview

LSB (Least Significant Bit) Image Steganography is a C programming project that demonstrates how to hide secret file data inside a BMP image using the Least Significant Bit (LSB) technique.

The project allows users to encode secret data into a BMP image and retrieve the hidden data through a decoding process.

The implementation uses bitwise operations, file handling, pointers, structures, and modular programming concepts in C.

## 2. Project Objectives

- Understand the fundamentals of image steganography.
- Implement LSB-based data hiding and extraction.
- Apply bitwise operations for data manipulation.
- Practice file handling in C.
- Understand command-line argument processing.
- Develop modular programming using separate source and header files.

## 3. Features

- Encode secret files into BMP images.
- Decode hidden files from stego images.
- Store secret file extension information.
- Store the original secret file size.
- Verify hidden data using a magic string (`#*`).
- Check image capacity before encoding.
- Support custom output image and decoded filename options.

## 4. Technologies Used

| Technology | Purpose |
|---|---|
| C Programming | Application development |
| GCC | Compilation |
| BMP | Cover image format |
| Bitwise Operations | LSB encoding and decoding |
| File Handling | Reading and writing files |
| Linux | Development and execution environment |

## 5. System Architecture

The project consists of three main modules:

- **Main Module:** Processes command-line arguments and selects the encoding or decoding operation.
- **Encoding Module:** Embeds secret file information into the BMP image.
- **Decoding Module:** Extracts hidden information and reconstructs the original file.

### Architecture Diagram

```mermaid
flowchart TD
    A[User Input] --> B[main.c]
    B --> C{Operation}
    C -->|Encoding| D[encode.c]
    C -->|Decoding| E[decode.c]
    D --> F[Source BMP Image]
    D --> G[Secret File]
    D --> H[Stego BMP Image]
    E --> H
    E --> I[Decoded Secret File]
```

## 6. Working Principle

This project uses the Least Significant Bit technique.

A byte of secret data contains 8 bits. Each bit is embedded into the least significant bit of one image data byte.

For example:

```text
Original image byte:  10110100
Secret data bit:              1
Modified image byte:  10110101
```

Only the least significant bit is modified.

### Encoding Process

1. Accept the source BMP image and secret file.
2. Validate the input file extensions.
3. Open the required files.
4. Calculate image capacity and secret file size.
5. Copy the 54-byte BMP header.
6. Encode the magic string (`#*`).
7. Encode the secret file extension size.
8. Encode the secret file extension.
9. Encode the secret file size.
10. Encode the secret file contents.
11. Copy the remaining image data.
12. Generate the stego image.

### Decoding Process

1. Accept the stego BMP image.
2. Open the image file.
3. Skip the 54-byte BMP header.
4. Extract and verify the magic string.
5. Decode the secret file extension size.
6. Decode the secret file extension.
7. Create the output file.
8. Decode the original secret file size.
9. Extract the secret file contents.
10. Save the reconstructed file.

## 7. Algorithm

### Encoding Algorithm

```text
START
  |
Read command-line arguments
  |
Validate source BMP and secret file
  |
Open input and output files
  |
Check image capacity
  |
Copy BMP header
  |
Encode magic string
  |
Encode secret file metadata
  |
Encode secret file contents
  |
Copy remaining image data
  |
Close files
  |
END
```

### Decoding Algorithm

```text
START
  |
Read command-line arguments
  |
Validate stego BMP image
  |
Open stego image
  |
Skip BMP header
  |
Decode magic string
  |
Verify magic string
  |
Decode file extension and size
  |
Create output file
  |
Decode secret file contents
  |
Save reconstructed file
  |
END
```

## 8. Project Structure

```text
LSB_Image_Steganography/
│
├── main.c
├── encode.c
├── encode.h
├── decode.c
├── decode.h
├── common.h
├── types.h
│
├── beautiful.bmp
├── README.md
└── .gitignore
```

### File Description

| File | Description |
|---|---|
| `main.c` | Main function and operation selection |
| `encode.c` | Encoding implementation |
| `encode.h` | Encoding structures and declarations |
| `decode.c` | Decoding implementation |
| `decode.h` | Decoding structures and declarations |
| `common.h` | Common definitions and magic string |
| `types.h` | User-defined data types and status enums |
| `beautiful.bmp` | Sample source BMP image |
| `README.md` | Project documentation |
| `.gitignore` | Files excluded from Git tracking |

## 9. Compilation

Compile the project using GCC:

```bash
gcc main.c encode.c decode.c -o lsb_stego
```

## 10. Execution

### Encoding

```bash
./lsb_stego -e beautiful.bmp secret.txt stego_img.bmp
```

The output image will be generated as `stego_img.bmp`.

If the output image filename is omitted, the program uses `stego_img.bmp` by default.

### Decoding

```bash
./lsb_stego -d stego_img.bmp decoded
```

The decoded file will be created using the extracted original extension, for example `decoded.txt`.

If the output filename is omitted, the default base filename is `decoded`.

The program asks whether you want to delete the decoded file after successful extraction.

## 11. Requirements

### Software Requirements

- GCC Compiler
- Linux Operating System
- Terminal

### Input Requirements

- A BMP source image.
- A non-empty secret file.
- A valid output filename when specified.

The secret file extension must fit the implementation's four-character extension limit, including the dot (for example, `.txt`).

## 12. Limitations

- The implementation is designed for BMP images.
- The BMP header handling assumes a 54-byte header.
- Image capacity calculation assumes three image bytes per pixel.
- The implementation does not encrypt the secret data.
- The secret file size is stored using an integer representation.
- Input validation and error handling can be further improved.

## 13. Future Improvements

- Improve file handling and error management.
- Add support for additional image formats.
- Improve memory management.
- Add stronger input validation.
- Implement encryption before embedding secret data.
- Develop automated encoding and decoding tests.

## 14. Author

**Chidananda Salmani**

B.E. Electrical and Electronics Engineering (2026)

Government Engineering College, Talakal

Visvesvaraya Technological University (VTU)

Currently pursuing Embedded Systems training at Emertxe Technologies.

**Career Interest:** Embedded Software Engineering | Embedded Firmware Development

---

*This project was developed as part of C programming and systems-level programming practice.*
