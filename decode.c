#include<stdio.h>
#include<string.h>
#include"decode.h"
#include"common.h"


// Define color macros for clean code
#define PURPLE  "\033[0;35m" // Regular Purple
#define BPURPLE "\033[1;35m" // Bold Purple
#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#define PINK    "\033[0;35m" // Magenta/Pink
#define RESET   "\033[0m"


Status validate_decode_args(char *argv[], DecodeInfo *decInfo, int argc)
{
     valide_design();
    /* Checking is number of arguments*/
    if(argc < 3)        
    {
        printf(RED "Insufficient arguments\n" RESET);
        return failure;
    }

    /*  validating 2nd argument extension */
    char *sub = strstr(argv[2], ".bmp");

    // checking the output file contains .bmp or not nd check at end .bmp\0 should be present 
    if(sub != NULL && strcmp(sub, ".bmp") == 0)     
    {
        strcpy(decInfo->output_image_fname, argv[2]);

      //printf("Valid BMP file\n");

        if(argc > 3)
        {
            strcpy(decInfo->decode_secret_file, argv[3]);
            /* this bcz if user passing decode secret file , user may gave whatever the extension
            so we are removing that extension using strchr , it just tell the position of that single 
            character  if it is present it will return its address or it wl return NULL */

            char *p = strchr(decInfo->decode_secret_file, '.');

            if(p != NULL)   // if any extension are prrsent then at then position . we are placeing \0
            {
                *p = '\0';
            }
            
            printf(YELLOW "\ndecode secret file name is : %s\n" RESET ,decInfo->decode_secret_file);
        }
        else
        {
            /* it is for default name for decode secret file*/
            strcpy(decInfo->decode_secret_file, "Decode_sec_file");

            printf(PINK "Decoded Secret file is not passing\n" RESET);

            printf(PINK "\nDefault secret file name is : %s\n" RESET,decInfo->decode_secret_file);
        }

        printf(GREEN "\nValidate Successfully \n\n"RESET);
        return success;
    }
    else
    {
        printf(RED "Error : Invalid file extension for source file %s\n" RESET, argv[2]);

        return failure;
    }
}



Status do_decoding( DecodeInfo *decInfo)
{
   
    if( open_image_file(decInfo)!= success)
    {
        printf(PINK "Error with opening the file :\n" RESET);
        return failure;
    }
    else if(open_image_file(decInfo) == success)
    {
        
    fseek(decInfo->output_image_fptr,54,SEEK_SET);   // to skip 54 bytes of header
   // printf("skiping the 54 bytes of header %lu",ftell(decInfo->output_image_fptr));
   
    if(decode_magic_string(MAGIC_STRING, decInfo)!= success)
    {
        return failure;
    }
    else
    {
      if(decode_secret_file_extn(decInfo) != success)
      {
      printf(PINK "Error decoding file extension\n"RESET);
      return failure;
      }

     if(decode_secret_file_data(decInfo) != success)
     {
      printf(PINK"Error decoding file data\n"RESET);
       return failure;
     }
    
    return success;
    }
    }
}

/* opneing only output image file */
Status open_image_file(DecodeInfo *decInfo)
{
    //printf("Filename = %s\n", decInfo->output_image_fname);
   
    decInfo->output_image_fptr= fopen(decInfo->output_image_fname,"r");
    if(decInfo->output_image_fptr == NULL)
    {
        
        printf(RED "Error: %s is an empty file \nExecution failed...\n"RESET ,decInfo->output_image_fname);
        return failure;
    }
    printf(YELLOW "\n%s output file is opened successfully\n" RESET,decInfo->output_image_fname);
   return success;
}

Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char buffer[8]; // magich string is character so we are using 8 bytes 

    char decode_magic_string[strlen(magic_string) + 1];   //strlen+1 is also we can use this for extention of scecret file

    int len=strlen(magic_string);

    for(int i = 0; i < len; i++)         // len is the size of the magic string"#*"
    { 
        fread(buffer, 1, 8, decInfo->output_image_fptr); 

        // decoding each character of magich string and storing then into a sting
        decode_magic_string[i] =decode_1byte_from_lsb(buffer, decInfo);
    }

    decode_magic_string[len] = '\0';   // at end it should be nullchar

    printf(GREEN " \nSuccessfully Decoded magic string  !!\n" RESET);

    // comparing strings with original magic string
    if(strcmp(decode_magic_string, magic_string) == 0)
    {
        printf(PURPLE"\nFile Opensed successfully\n" RESET);
        return success;
    }
    else
    {
        printf(PINK "Magic strings are NOT same\n" RESET );
        return failure;
    }
}


Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    printf(BLUE "\nEntering decode_secret_file_extn\n" RESET );

    char buffer[32];  // for size of extension

    char buffer_8[8];  // for extension

    // Safety check , if outfile is empty or not
    if(decInfo->output_image_fptr == NULL)
    {
        printf(PINK"Input file not opened\n"RESET);
        return failure;
    }

    /* STEP 1: Read 4 bytes (extension size) from output image */
   
    fread(buffer, 1, 32, decInfo->output_image_fptr);  // reading size of extension

    /* decoding the 32 bytes of size of file extension size */
    decInfo->secret_extn_size = decode_4byte_from_lsb(buffer);

    //printf(PURPLE "\nExtension size: %d\n" RESET , decInfo->secret_extn_size);

    
    /* STEP 2: Decode extension characters */
    char secret_file_extn[decInfo->secret_extn_size + 1];

    for(int i = 0; i < decInfo->secret_extn_size; i++)
    {
        fread(buffer_8, 1, 8, decInfo->output_image_fptr);

        /* decoding the extension of decoded seceret file */
        secret_file_extn[i] =decode_1byte_from_lsb(buffer_8, decInfo);
    }

    /* NULL terminate string */
    secret_file_extn[decInfo->secret_extn_size] = '\0';

    /* at 1st we just giving name for decode sceret file now we have to concatinate 
    that with secret file */
    strcat(decInfo->decode_secret_file, secret_file_extn);
   
    printf(YELLOW "\nSecret file name: %s\n" RESET, decInfo->decode_secret_file);

    /* STEP 4: Open output file */
    decInfo->secret_fptr = fopen(decInfo->decode_secret_file, "w");

    if(decInfo->secret_fptr == NULL)
    {
        printf("Error opening output file\n");
        return failure;
    }

    printf(GREEN "\nthe decoded secret file extension Successfully\n\n" RESET);
    return success;
}


/* for data of decoded secret file*/
Status decode_secret_file_data(DecodeInfo *decInfo)
{
       
     //printf("secret file size %ld\n",decInfo->secret_file_size);
       
     char buffer[32];
    
        fread(buffer,1,32,decInfo->output_image_fptr); // reading the secret file size

        decInfo->secret_file_size = decode_4byte_from_lsb(buffer);  // decoding the secret file size

       unsigned long int secret_file_size = decInfo->secret_file_size;       // passing size of secret file and buffer
      
       printf(GREEN "Secret file size decoded successfuly  !!\n" RESET );

       /* This is for the data in the secret file */
       char buffer_8[8]; 
       char ch;
      //printf("The secret file conetent :\n");
      for (int i = 0; i < secret_file_size; i++)             // 
      {
        fread(buffer_8,1,8,decInfo->output_image_fptr);

        ch= decode_1byte_from_lsb(buffer_8,decInfo);                              // passing each character and buffer and decoding the each byte
       
        fwrite(&ch,1,1,decInfo->secret_fptr);               // writing them into secret file
        //printf("%c",ch);
      }
      printf(GREEN "\nData decoded successfully\n\n"RESET);
      return success;
}

char decode_1byte_from_lsb(char *buffer_8,DecodeInfo *decInfo )
{
    /* Get the lsb bit from encoded data and replace the msb bit */
    unsigned int data=0; // Initialize data to 0 before setting bits
    for (int i = 0; i < 8; i++)
    {
        
        int bit = buffer_8[i] & 1; // Get the least significant bit
        data = data | (bit << (7 - i)); // Shift data left and add the lsb bit
         
    }

    return data;

}

int decode_4byte_from_lsb(char *buffer)
{
    /* Get the lsb bit from encoded data and replace the msb bit */
    
   unsigned int data = 0; // Initialize data to 0 before setting bits
    for (int i = 0; i < 32; i++)
    {
         
        int bit = buffer[i] & 1; // Get the least significant bit
        data = data | (bit << (31 - i)); // Shift data left and add the lsb bit
        
    }
    return data;

}

