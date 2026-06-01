#ifndef DECODE_H
#define DECODE_H

#include "types.h"

#define MAX_FILE_SUFFIX 4
#define MAX_DECODE_BUF_SIZE 8

typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output File Info */
    char output_fname[32];
    FILE *fptr_output;

    /* Decoded Data Holders */
    char extn_secret_file[MAX_FILE_SUFFIX];
    long size_secret_file;

    char image_data[MAX_DECODE_BUF_SIZE];

} DecodeInfo;


/* Read and validate args */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Open stego and output files */
Status open_decode_files(DecodeInfo *decInfo);

/* Decode Master Function */
Status do_decoding(DecodeInfo *decInfo);

/* Decode magic string */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode size (32 bits) */
Status decode_size_from_lsb(DecodeInfo *decInfo, int *size);

/* Decode extension size then extension string */
Status decode_secret_file_extn_size(DecodeInfo *decInfo, int *size);
Status decode_secret_file_extn(DecodeInfo *decInfo, int size);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode a byte from 8 bytes LSB */
char decode_byte_from_lsb(char *buffer);

/* Decode data generic */
Status decode_data_from_image(char *data, int size, DecodeInfo *decInfo);

#endif
