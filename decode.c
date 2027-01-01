#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // 1. Validate stego .bmp image
    char *bmp_ext = strrchr(argv[2], '.');
    if (bmp_ext != NULL && strcmp(bmp_ext, ".bmp") == 0)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        fprintf(stderr, "ERROR: Stego image must be a .bmp file\n");
        return e_failure;
    }

    // 2. Store optional output base filename (strip extension if user typed one)
    if (argv[3] != NULL)
    {
        strncpy(decInfo->output_fname, argv[3], MAX_OUTPUT_FNAME - MAX_FILE_SUFFIX - 1);
        decInfo->output_fname[MAX_OUTPUT_FNAME - MAX_FILE_SUFFIX - 1] = '\0';

        char *dot = strrchr(decInfo->output_fname, '.');
        if (dot != NULL)
        {
            *dot = '\0'; // Remove user extension so decoded extension can be appended cleanly
        }
    }
    else
    {
        strcpy(decInfo->output_fname, "decoded");
    }

    return e_success;
}

/* Open stego image file */
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
    }

    decInfo->fptr_output = NULL;
    return e_success;
}

/* Skip 54-byte BMP header */
Status skip_bmp_header(FILE *fptr_stego_image)
{
    if (fseek(fptr_stego_image, 54, SEEK_SET) != 0)
    {
        return e_failure;
    }
    return e_success;
}

/* Decode 1 byte from 8 image bytes (MSB to LSB) */
char decode_byte_from_lsb(char *arr)
{
    unsigned char ch = 0;
    for (int i = 0; i < 8; i++)
    {
        ch = (ch << 1) | (arr[i] & 1);
    }
    return (char)ch;
}

/* Decode 32-bit integer from 32 image bytes (MSB to LSB) */
int decode_int_from_image(char *arr)
{
    unsigned int size = 0;
    for (int i = 0; i < 32; i++)
    {
        size = (size << 1) | (arr[i] & 1);
    }
    return (int)size;
}

/* Decode a string of characters from image LSBs */
Status decode_string_from_image(char *str, int size, DecodeInfo *decInfo)
{
    char arr[8];
    for (int i = 0; i < size; i++)
    {
        if (fread(arr, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            return e_failure;
        }
        str[i] = decode_byte_from_lsb(arr);
    }
    str[size] = '\0';
    return e_success;
}

/* Decode and verify Magic String */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    int magic_len = strlen(magic_string);
    char decoded_magic[magic_len + 1];

    if (decode_string_from_image(decoded_magic, magic_len, decInfo) == e_failure)
    {
        return e_failure;
    }

    if (strcmp(decoded_magic, magic_string) == 0)
    {
        return e_success;
    }

    fprintf(stderr, "ERROR: Magic string mismatch. Image does not contain hidden data.\n");
    return e_failure;
}

/* Decode secret file extension size */
Status decode_size_extn(DecodeInfo *decInfo)
{
    char arr[32];
    if (fread(arr, 32, 1, decInfo->fptr_stego_image) != 1)
    {
        return e_failure;
    }

    decInfo->size_extn = decode_int_from_image(arr);

    if (decInfo->size_extn <= 0 || decInfo->size_extn > MAX_FILE_SUFFIX)
    {
        fprintf(stderr, "ERROR: Invalid decoded file extension size (%d)\n", decInfo->size_extn);
        return e_failure;
    }

    return e_success;
}

/* Decode secret file extension and open output file */
Status decode_output_file_extn(DecodeInfo *decInfo)
{
    if (decode_string_from_image(decInfo->extn_output_file, decInfo->size_extn, decInfo) == e_failure)
    {
        return e_failure;
    }

    // Append decoded extension (e.g., ".txt") to base output filename
    strcat(decInfo->output_fname, decInfo->extn_output_file);

    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");
    if (decInfo->fptr_output == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to create output file %s\n", decInfo->output_fname);
        return e_failure;
    }

    printf("INFO: Output file created as %s\n", decInfo->output_fname);
    return e_success;
}

/* Decode secret file size */
Status decode_output_file_size(DecodeInfo *decInfo)
{
    char arr[32];
    if (fread(arr, 32, 1, decInfo->fptr_stego_image) != 1)
    {
        return e_failure;
    }

    decInfo->size_output_file = decode_int_from_image(arr);

    if (decInfo->size_output_file <= 0)
    {
        fprintf(stderr, "ERROR: Invalid decoded secret file size (%d)\n", decInfo->size_output_file);
        return e_failure;
    }

    return e_success;
}

/* Decode secret file data and write to output file */
Status decode_output_file_data(DecodeInfo *decInfo)
{
    char arr[8];
    char ch;

    for (int i = 0; i < decInfo->size_output_file; i++)
    {
        if (fread(arr, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            return e_failure;
        }
        ch = decode_byte_from_lsb(arr);
        if (fwrite(&ch, 1, 1, decInfo->fptr_output) != 1)
        {
            return e_failure;
        }
    }

    return e_success;
}

/* Master decoding workflow */
Status do_decoding(DecodeInfo *decInfo)
{
    if (open_decode_files(decInfo) == e_success)
    {
        printf("INFO: Opened stego image file successfully\n");
    }
    else
    {
        return e_failure;
    }

    if (skip_bmp_header(decInfo->fptr_stego_image) == e_success)
    {
        printf("INFO: Skipped 54-byte BMP header\n");
    }
    else
    {
        fprintf(stderr, "ERROR: Failed to skip BMP header\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    if (decode_magic_string(MAGIC_STRING, decInfo) == e_success)
    {
        printf("INFO: Magic string verified successfully\n");
    }
    else
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    if (decode_size_extn(decInfo) == e_success)
    {
        printf("INFO: Decoded file extension size (%d)\n", decInfo->size_extn);
    }
    else
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    if (decode_output_file_extn(decInfo) == e_success)
    {
        printf("INFO: Decoded file extension (%s)\n", decInfo->extn_output_file);
    }
    else
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    if (decode_output_file_size(decInfo) == e_success)
    {
        printf("INFO: Decoded secret file size (%d bytes)\n", decInfo->size_output_file);
    }
    else
    {
        fclose(decInfo->fptr_stego_image);
        fclose(decInfo->fptr_output);
        return e_failure;
    }

    if (decode_output_file_data(decInfo) == e_success)
    {
        printf("INFO: Decoded secret file data successfully\n");
    }
    else
    {
        fprintf(stderr, "ERROR: Failed while decoding secret file data\n");
        fclose(decInfo->fptr_stego_image);
        fclose(decInfo->fptr_output);
        return e_failure;
    }

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);


    // Ask the user if they want to delete the decoded file
    char choice;
    printf("Do you want to delete '%s'? (y/n): ", decInfo->output_fname);
    scanf(" %c", &choice); // Leading space skips any leftover newline character

    if (choice == 'y' || choice == 'Y')
    {
        if (remove(decInfo->output_fname) == 0)
        {
            printf("INFO: '%s' deleted successfully.\n", decInfo->output_fname);
        }
        else
        {
            perror("ERROR: Failed to delete file");
        }
    }
    else
    {
        printf("INFO: '%s' saved.\n", decInfo->output_fname);
    }

    return e_success;
}