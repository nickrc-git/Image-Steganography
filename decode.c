#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"
#include "types.h"

/* Validate args */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (strstr(argv[2], ".bmp") == NULL)
        return e_failure;

    decInfo->stego_image_fname = argv[2];

    if (argv[3] != NULL)
        strcpy(decInfo->output_fname, argv[3]);
    else
        strcpy(decInfo->output_fname, "decoded.txt");

    return e_success;
}

/* Open files */
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    if (decInfo->fptr_stego_image == NULL)
        return e_failure;

    decInfo->fptr_output = fopen(decInfo->output_fname, "w");
    if (decInfo->fptr_output == NULL)
        return e_failure;

    return e_success;
}

/* Decode one byte */
char decode_byte_from_lsb(char *buffer)
{
    char data = 0;
    for(int i = 0; i < 8; i++)
    {
        data |= (buffer[i] & 1) << (7 - i);
    }
    return data;
}

/* Decode generic data */
Status decode_data_from_image(char *data, int size, DecodeInfo *decInfo)
{
    for(int i = 0; i < size; i++)
    {
        fread(decInfo->image_data, 8, 1, decInfo->fptr_stego_image);
        data[i] = decode_byte_from_lsb(decInfo->image_data);
    }
    return e_success;
}

/* Decode magic string */
Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic[3];
    magic[2] = '\0';

    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    decode_data_from_image(magic, strlen(MAGIC_STRING), decInfo);

    if(strcmp(magic, MAGIC_STRING) == 0)
        return e_success;

    return e_failure;
}

/* Decode size (32 bits) */
Status decode_size_from_lsb(DecodeInfo *decInfo, int *size)
{
    char buffer[32];
    fread(buffer, 32, 1, decInfo->fptr_stego_image);

    *size = 0;
    for(int i = 0; i < 32; i++)
        *size |= ((buffer[i] & 1) << i);

    return e_success;
}

/* Extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo, int *size)
{
    return decode_size_from_lsb(decInfo, size);
}

/* Extension */
Status decode_secret_file_extn(DecodeInfo *decInfo, int size)
{
    decode_data_from_image(decInfo->extn_secret_file, size, decInfo);
    decInfo->extn_secret_file[size] = '\0';
    return e_success;
}

/* Secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    int size;
    decode_size_from_lsb(decInfo, &size);
    decInfo->size_secret_file = size;
    return e_success;
}

/* Secret data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    for(long i = 0; i < decInfo->size_secret_file; i++)
    {
        fread(decInfo->image_data, 8, 1, decInfo->fptr_stego_image);
        char ch = decode_byte_from_lsb(decInfo->image_data);
        fputc(ch, decInfo->fptr_output);
    }
    return e_success;
}

/* Master Decode */
Status do_decoding(DecodeInfo *decInfo)
{
    if(open_decode_files(decInfo) != e_success)
    {
        printf("Failed to open decode files\n");
        return e_failure;
    }

    if(decode_magic_string(decInfo) != e_success)
    {
        printf("Magic string mismatch\n");
        return e_failure;
    }

    int extn_size;
    decode_secret_file_extn_size(decInfo, &extn_size);
    decode_secret_file_extn(decInfo, extn_size);

    decode_secret_file_size(decInfo);

    decode_secret_file_data(decInfo);

    printf("Decoding Successful\n");
    return e_success;
}
