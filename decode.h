#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h" // Contains user defined types

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4
#define MAX_OUTPUT_FNAME 100

/*
 * Structure to store information required for
 * decoding secret file from stego image
 */
typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output Secret File Info */
    char output_fname[MAX_OUTPUT_FNAME];
    FILE *fptr_output;
    int size_extn;
    char extn_output_file[MAX_FILE_SUFFIX + 1];
    int size_output_file;

} DecodeInfo;

/* Decoding function prototypes */

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Open stego image file (named separately from encode's open_files to avoid linker conflict) */
Status open_decode_files(DecodeInfo *decInfo);

/* Skip 54-byte BMP header */
Status skip_bmp_header(FILE *fptr_stego_image);

/* Decode and verify Magic String */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/* Decode secret file extension size */
Status decode_size_extn(DecodeInfo *decInfo);

/* Decode secret file extension and open output file */
Status decode_output_file_extn(DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_output_file_size(DecodeInfo *decInfo);

/* Decode secret file data and write to output file */
Status decode_output_file_data(DecodeInfo *decInfo);

/* Decode a string of characters from image LSBs */
Status decode_string_from_image(char *str, int size, DecodeInfo *decInfo);

/* Decode 1 byte from 8 image bytes */
char decode_byte_from_lsb(char *arr);

/* Decode 32-bit integer from 32 image bytes */
int decode_int_from_image(char *arr);

#endif
