#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include <string.h>

int main(int argc, char *argv[])
{
    //validate CLA
    EncodeInfo E1;

    int choice = check_operation_type(argv);
    if(choice == e_encode)
    {
        printf("Encoding is selected\n");
        if(read_and_validate_encode_args(argv, &E1) ==  e_success)
        {
            printf("Info: Read and validate is success\n");
            if(do_encoding(&E1) ==  e_success)
            {
                printf("Encoding is successful\n");
            }
            else
            {
                printf("Failed to encode\n");
                return 0;
            }
        }
        else
        {
            printf("Failed to read and validate encode args\n");
            return 0;
        }
    }
    else if(choice == e_decode)
    {
        printf("Decoding is selected\n");

        DecodeInfo D1;

        if(read_and_validate_decode_args(argv, &D1) == e_success)
        {
            printf("Info: Read and validate decode args success\n");

            if(do_decoding(&D1) == e_success)
            {
                printf("Decoding successful\n");
            }
            else
            {
                printf("Decoding failed\n");
                return 0;
            }
        }
        else
        {
            printf("Failed to read and validate decode args\n");
            return 0;
        }
    }
    else
    {
        printf("Invalid operation\nUsage:\n");
        printf("For Encoding: ./a.out -e beautiful.bmp secret.txt stego.bmp\n");
        printf("For Decoding: ./a.out -d stego.bmp output.txt\n");
    }
    return 0;
}