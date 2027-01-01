#include <stdio.h>
#include<string.h>
#include "decode.h"
#include "encode.h"
#include "types.h"

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }


}

int main(int argc , char *argv[])
{
    if (argc < 3)
    {
        fprintf(stderr, "Usage:\n");
        fprintf(stderr, "  Encoding: %s -e <source.bmp> <secret.txt> [stego.bmp]\n", argv[0]);
        fprintf(stderr, "  Decoding: %s -d <stego.bmp> [output_filename]\n", argv[0]);
        return e_failure;
    }
    OperationType operation_info = check_operation_type(argv);

    if(operation_info == e_encode)
    {
        if(argc<4||argc>5)
        {
            fprintf(stderr, "Error: Invalid arguments for encoding.\n");
            fprintf(stderr, "Usage: %s -e <source.bmp> <secret.txt> [stego.bmp]\n", argv[0]);
            return e_failure;
        }
        // do_encode
        EncodeInfo encInfo;
        if(read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            // ptintf("Encoding is selected and validated\n");
            if(do_encoding(&encInfo) == e_success)
            {
                printf("Encoding is completed\n");
            }
            else
            {
                printf("ERROR: Encoding is FAILED\n");
                return e_failure;
            }
        }
        else
        {
            printf("ERROR: Reading and Validation is FAILED\n");
            return e_failure;
        }
    }
    else if(operation_info == e_decode)
    {
        //do_decode
        if (argc < 3 || argc > 4)
        {
            fprintf(stderr, "Error: Invalid arguments for decoding.\n");
            fprintf(stderr, "Usage: %s -d <stego.bmp> [output_filename]\n", argv[0]);
            return e_failure;
        }

        DecodeInfo decInfo;
        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            if (do_decoding(&decInfo) == e_success)
            {
                printf("INFO: Decoding completed successfully.\n");
            }
            else
            {
                fprintf(stderr, "ERROR: Decoding failed.\n");
                return e_failure;
            }
        }
        else
        {
            fprintf(stderr, "ERROR: Invalid decoding file arguments.\n");
            return e_failure;
        }

    }
    else if(operation_info == e_unsupported)
    {
        printf("ERROR: Invalid Operation");
        return e_failure;
        // Print error
        // exit;
    }
}
