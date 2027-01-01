#include <stdio.h>
#include <string.h>
#include "common.h"
#include "encode.h"
#include "types.h"
/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(uint), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(uint), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = 
        fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("Source image");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = 
        fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("Secret file");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
        fclose(encInfo->fptr_src_image);
    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = 
        fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("Stego image");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);
    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint size = ftell(fptr);
    rewind(fptr);
    return size;
}
Status check_capacity(EncodeInfo *encInfo)
{
    uint size_src_image = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if (encInfo->size_secret_file == 0)
    {
        printf("ERROR: Secret file is empty.\n");
        return e_failure;
    }
    //Move the secret_fptr to the last
    // fseek(encInfo->fptr_secret,0,SEEK_END);

    int size_secret_file = ftell(encInfo->fptr_secret);

    rewind(encInfo->fptr_secret);

    int data_size = strlen(MAGIC_STRING) + 
                    sizeof(int) + 
                    strlen(encInfo->extn_secret_file) + 
                    sizeof(int) + 
                    encInfo->size_secret_file;

    if(size_src_image>= data_size * 8)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{

    char *bmp_ext = strrchr(argv[2], '.');
    if (bmp_ext != NULL && strcmp(bmp_ext, ".bmp") == 0)
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("ERROR: Source image must be a .bmp file\n");
        return e_failure;
    }
    
    char *sec_ext = strrchr(argv[3], '.');
    if (sec_ext != NULL && strlen(sec_ext) <= MAX_FILE_SUFFIX)
    {
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file, sec_ext);
    }
    else
    {
        printf("ERROR: Secret file must have a valid extension (max 4 chars)\n");
        return e_failure;
    }

    if (argv[4] != NULL)
    {
        char *out_ext = strrchr(argv[4], '.');
        if (out_ext != NULL && strcmp(out_ext, ".bmp") == 0)
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            printf("ERROR: Output image must be a .bmp file\n");
            return e_failure;
        }
    }
    else
    {
        encInfo->stego_image_fname = "stego_img.bmp";
    }

    return e_success;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    rewind(fptr_src_image);
    char arr[54];
    fread(arr, 54, 1, fptr_src_image);
    fwrite(arr, 54, 1, fptr_dest_image);

    return e_success;
}

Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
    encode_string_to_image(magic_string, strlen(magic_string),encInfo);
    return e_success;
}

Status encode_size_extn(EncodeInfo *encInfo)
{
    char arr[32];
    if(fread(arr, 32, 1, encInfo->fptr_src_image)!=1)
    {
        return e_failure;
    }
    encode_int_to_image(strlen(encInfo->extn_secret_file), arr);
    if(fwrite(arr, 32, 1, encInfo->fptr_stego_image)!=1)
    {
        return e_failure;
    }
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    encode_string_to_image((char *)file_extn, strlen(file_extn), encInfo);
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr, 32, 1, encInfo->fptr_src_image);
    encode_int_to_image((int)file_size, arr);
    fwrite(arr, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char str[encInfo->size_secret_file + 1];
    rewind(encInfo->fptr_secret);
    // fwrite(str, encInfo->size_secret_file, 1, encInfo->fptr_secret);
    if(fread(str,encInfo->size_secret_file,1,encInfo->fptr_secret)!=1)
    {
        return e_failure;
    }
    str[encInfo->size_secret_file]='\0';
    encode_string_to_image(str, encInfo->size_secret_file, encInfo);
    return e_success;
}

/* Copy remaining image bytes */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while (fread(&ch, 1, 1, fptr_src) > 0)
    {
        if (fwrite(&ch, 1, 1, fptr_dest) != 1)
        {
            return e_failure;
        }
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_success)
    {
        printf("Open files is Completed\n");
        // pf(open files is completed);
    }
    else
    {
        printf("Error: open files is a failure\n");
        // pf(Open files is a failure);
        return e_failure;
    }

    if(check_capacity(encInfo) == e_success)
    {
        printf("INFO: Check capacity is successful\n");
    }
    else
    {
        printf("ERROR: Image capacity is insufficient\n");
        // Pf(Error);
        return e_failure;
    }

    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        printf("INFO: Copied BMP header successfully\n");
    }
    else
    {
        printf("ERROR: Failed to copy BMP header\n");
        return e_failure;
    }

    if (encode_magic_string(MAGIC_STRING, encInfo) == e_success)
    {
        printf("INFO: Encoded magic string successfully\n");
    }
    else
    {
        printf("ERROR: Failed to encode magic string\n");
        return e_failure;
    }

    if (encode_size_extn(encInfo) == e_success)
    {
        printf("INFO: Encoded secret file extension size successfully\n");
    }
    else
    {
        printf("ERROR: Failed to encode secret file extension size\n");
        return e_failure;
    }

    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
    {
        printf("INFO: Encoded secret file extension successfully\n");
    }
    else
    {
        printf("ERROR: Failed to encode secret file extension\n");
        return e_failure;
    }

    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
    {
        printf("INFO: Encoded secret file size successfully\n");
    }
    else
    {
        printf("ERROR: Failed to encode secret file size\n");
        return e_failure;
    }

    if (encode_secret_file_data(encInfo) == e_success)
    {
        printf("INFO: Encoded secret file data successfully\n");
    }
    else
    {
        printf("ERROR: Failed to encode secret file data\n");
        return e_failure;
    }

    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        printf("INFO: Copied remaining image data successfully\n");
    }
    else
    {
        printf("ERROR: Failed to copy remaining image data\n");
        return e_failure;
    }

    // close all the files();
    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    return e_success;

}


void encode_string_to_image(char *str, int size, EncodeInfo *encInfo)
{
    char arr[8];
    for(int i = 0; i < size ; i++)
    {
        fread(arr, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(str[i], arr);
        fwrite(arr, 8, 1, encInfo->fptr_stego_image);
    }
}

void encode_byte_to_lsb(char ch, char *arr)
{
    for(int i = 0; i < 8; i++)
    {
        unsigned char bit = ((unsigned char)ch>>(7-i)&1);
        arr[i] = (arr[i] & (~1))| bit;
    }
}

void encode_int_to_image(int size, char *arr)
{
    for(int i = 0; i < 32; i++)
    {
        unsigned int bit =((unsigned int)size>>(31-i))&1;
        arr[i]=(arr[i]&(~1)) | bit;
    }
}