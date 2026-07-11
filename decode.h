#define DECODE_H
#define DECODE_H
#include<stdio.h>
#include"common.h"

typedef struct DecodeInfo
{
    FILE *secret_fptr;                   // => File pointer for secret_file
    int secret_extn_size;                // => Store the secret file extn size
    unsigned long int secret_file_size;  // =>Store the file size

    char output_image_fname[100];        // => Store the Output_img_fname
    FILE *output_image_fptr;             // => File pointer for output_Img


    char decode_secret_file[100];        // => for decoded secret file name
    
}DecodeInfo;

Status validate_decode_args(char *argv[], DecodeInfo *decInfo,int argc);
Status do_decoding( DecodeInfo *decInfo);
Status open_image_file(DecodeInfo *decInfo);
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);
Status decode_secret_file_extn(DecodeInfo *decInfo);
Status decode_secret_file_data(DecodeInfo *decInfo);
char decode_1byte_from_lsb(char *buffer_8,DecodeInfo *decInfo);
int decode_4byte_from_lsb(char *buffer);
void design_decode(void);
void  valide_design(void);