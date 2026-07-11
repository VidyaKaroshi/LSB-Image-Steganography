#include <stdio.h>
#include "encode.h"
//#include "types.h"
#include"common.h"
#include<string.h>


// Define color macros for clean code
#define PURPLE  "\033[0;35m" // Regular Purple
#define BPURPLE "\033[1;35m" // Bold Purple
#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#define PINK    "\033[0;35m" // Magenta/Pink
#define RESET   "\033[0m"

/* validation for the encoding and decoding files */
Status validate_encode_args(char *argv[], EncodeInfo *encInfo,int argc)         
{
      valide_design();
    // for source file validation
     char *sub=strstr(argv[2],".bmp");               // checking the source file contains .bmp or not
       if(sub != NULL && strcmp(sub, ".bmp") == 0)   // if it contains check at end .bmp\0 should be present 
        {
            /* assigning address of source file to the its file   */ 
            encInfo->src_image_fname=argv[2];             
            printf(BPURPLE"Source file is present : %s \n\n" RESET,argv[2]);

            /* checking which extension we have for secret file */

             char *extn_secret[5]={".txt",".c",".cpp"};             
             int i=0; 
                for (int i = 0; i < 3; i++)                                    // we have 3 extensions means rows of 2d array is 3 so, 3 times it wl run
                { 
                    char *secret_ext=strstr(argv[3],extn_secret[i]);          //  we are comparing each extension 

                    if (secret_ext !=NULL)                                   // if any extensions are match then we wl enter to this condition
                    { 
                        // size of the secret file extension
                        strcpy(encInfo->secret_extn, extn_secret[i]);                    // coping the secret file extension
                        encInfo->secret_extn_size =strlen(encInfo->secret_extn);        //  assigning the secret file extension size

                        
                        printf(BLUE "\n1.Secret file extension = %s\n" RESET , encInfo->secret_extn);    // printing secret file extension name

                        printf(BLUE "2.Secret file extension size = %u\n" RESET ,encInfo->secret_extn_size); // printing the size of the extension

                        // secret file name
                        encInfo->secret_fname=argv[3];                                      // if its match then store it into its structure name

                        if(strcmp(argv[3],"secret.txt") ==0)
                        {
                           printf(BLUE "3.Secret file name is %s \n\n" RESET,encInfo->secret_fname);           // printing its file name
                        }
                        else
                        {
                            printf(RED "\nBUT %s is not valid secret file \n" RESET,argv[3]);
                            return failure;
                        }
                        
                        /* Checking that user is passing the outfile or not */
                        if (argc > 4)                                                     
                        {
                            char *op_extn=strstr(argv[4],".bmp");             // if output file is present then checking that it have .bmp extension or not
                           
                            if (op_extn != NULL)
                            {
                               
                             encInfo->output_image_fname=argv[4];           // storing the output file name to the output_image_fname
                            
                             printf(BLUE "User passed output file as %s\n\n" RESET,encInfo->output_image_fname);
                             return success;
                            }

                            else
                            {
                                printf(RED "Invalid extension for output file :%s\nPlease enter .bmp extension file \n" RESET,argv[4]);
                               return failure;
                            }
                           
                        }
                        else
                        {
                            
                            /* If output file is not present then user have to create this file */
                            printf(YELLOW "Create default output file \n\n" RESET);
                            encInfo->output_image_fname = "output.bmp";
                            printf(YELLOW "The difault name for output file is %s\n" RESET,encInfo->output_image_fname);
                            return success;
                        }
                        
                        
                    }
                    else
                    {
                        printf(RED "Invalid secret file : %s \nPlease Enter valid file\n " RESET,argv[3]);
                        return failure;
                    }
                    
                    
                }
        }
        else
        {
            printf(RED "Error: Soruce file extension is not valid, please enter correct source file\n" RESET);
            return failure;
           
        }
     
}

// for the checking the capacity of the source file
Status check_capacity(EncodeInfo *encInfo)
{
    // it is for image size 
    unsigned int image_capacity=get_image_size_for_bmp(encInfo->src_image_fptr);
   
    /* finding the secret file size */
    encInfo->secret_file_size=get_file_size(encInfo->secret_fptr);
    printf(BPURPLE "\nsecret_file_size : %lu is successfuly read !!😎\n" RESET,encInfo->secret_file_size);


    /* taking the total encoding size */
    long int encoding_length= strlen(MAGIC_STRING) + encInfo->secret_extn_size + strlen(encInfo->secret_extn) + 4 /*extension size is int */+ encInfo -> secret_file_size;
    
    /* we are checking, always image capacity should be greater then encoding length so that we can encode the data */
    if(image_capacity > encoding_length)
    {
        printf(YELLOW "\nImage file is capabal of storing secret file\n\n" RESET);
        return success;
    }
    else
    {
        printf( PINK "Failed : Due to Image file is not capable of storing secret file \n\n " RESET );
        return failure;
    }
    
    
}

/*  This do encoding contains all the functions */
Status do_encoding( EncodeInfo *encInfo)
{
    
    if(open_files(encInfo) == success)
    {
        if(check_capacity(encInfo)== success)
        {
            if(copy_bmp_header(encInfo)== success)
            {
                if(encode_magic_string(MAGIC_STRING, encInfo) == success)
                {
                    if(encode_secret_file_extn(encInfo)== success)
                    {
                        if(encode_secret_file_data(encInfo)== success)
                            copy_remaining_img_data(encInfo);
                        
                    }
                }
            }
   
        }
    
    }
    
   return success;
}

/* Get image size
   * Input: Image file ptr
   * Output: width * height * bytes per pixel (3 in our case)
   * Description: In BMP Image, width is stored in offset 18,
   * and height after that. size is 4 bytes
 */
unsigned int get_image_size_for_bmp(FILE *fptr_image)
{
    unsigned int width, height;
    // Seek to 18th byte 
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    
    fread(&width, sizeof(int), 1, fptr_image);
  //  printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    //printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}


/* 
   * Get File pointers for i/p and o/p files
   * Inputs: Src Image file, Secret file and
   * Stego Image file
   * Output: FILE pointer for above files
   * Return Value: success or failure, on file errors
*/
Status open_files(EncodeInfo *encInfo)
{
    encInfo->src_image_fptr = fopen(encInfo->src_image_fname, "r");

    if (encInfo->src_image_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return failure;
    }

    encInfo->secret_fptr = fopen(encInfo->secret_fname, "r");
    printf("Secret file name %s \n",encInfo->secret_fname);
    if (encInfo->secret_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return failure;
    }

    encInfo->output_image_fptr = fopen(encInfo->output_image_fname, "w");
    printf("Outfile name %s",encInfo->output_image_fname);
    if (encInfo->output_image_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->output_image_fname);

    	return failure;
    }

    return success;
}


// for secret file size(i,e content of secret file size)
unsigned int get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);              // it wl points at last character position ao that will be our secret file size
    return ftell(fptr);                 // so using ftell we are returning that size of data in the secret file
         
}

// copying bmp image header
Status copy_bmp_header(EncodeInfo *encInfo)
{
    fseek(encInfo->src_image_fptr,0,SEEK_SET);          // taking src image file at the 0 th postion  
   // printf("src_image_fptr is at %ld position\n\n",ftell(encInfo->src_image_fptr));

    /*  Coping header file */
    char header[54];
    fread(header,1,54,encInfo->src_image_fptr);
    fwrite(header,1,54,encInfo->output_image_fptr);

    return success;
}


// to store the magic string
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
 char buffer[8];
 // reading  8 bytes of data from src_file
 // also it should happen 2 times bcz length of the magic string is 2 so each time it read 8 bytes 1byte =8 bytes we need

 int len=strlen(magic_string);

 for (int i = 0; i < len; i++)                
 {
    fread(buffer,1,8,encInfo->src_image_fptr);
    encode_1byte_to_lsb(magic_string[i], buffer);     //passing each character from the magic string
    fwrite(buffer,1,8,encInfo->output_image_fptr);
 }
 printf(GREEN "\nMagic string data is encoded successfully !! \n"RESET);
 return success;

}

// encoding the secret file extension
Status encode_secret_file_extn(EncodeInfo *encInfo)
{
     char buffer[32];                                     //  extension is always int so int contains 32 biths so 32 bytes we need for encoding
    
        fread(buffer,1,32,encInfo->src_image_fptr);        // reding 32 bytes 
        
        encode_4byte_to_lsb(strlen(encInfo->secret_extn),buffer);   // encoding those 32 bytes 
       
        fwrite(buffer,1,32,encInfo->output_image_fptr);       // wrting encoded 32 bytes into o/p file

        
        /* extension .txt is the character so character contains 1 byets 1 =8 bits , so here 8 bytes we need for encode */
     char buffer_8[8];
     for (int i = 0; i < strlen(encInfo->secret_extn); i++)       
     {
        fread(buffer_8,1,8,encInfo->src_image_fptr);             
        encode_1byte_to_lsb(encInfo->secret_extn[i],buffer_8);     // each byte we are encoding using 1byte from lsb function
        fwrite(buffer_8,1,8,encInfo->output_image_fptr);
     }
       // printf("Encoding extension size = %ld\n",strlen(encInfo->secret_extn));

       printf(GREEN "\nSecret file extension encoded successfully \n"RESET);
        return success;
    
}


// reading the secret file size, data  and writing them to o/p file
Status encode_secret_file_data(EncodeInfo *encInfo)
{
     rewind(encInfo->secret_fptr);                                  // to get file pointer at 0th position
   //  printf("secret file size %ld\n",encInfo->secret_file_size);
       char buffer[32];
    
        fread(buffer,1,32,encInfo->src_image_fptr);
        encode_4byte_to_lsb(encInfo->secret_file_size,buffer);       // passing size of secret file and buffer
        fwrite(buffer,1,32,encInfo->output_image_fptr);

  
      char buffer_8[8]; 
      char ch;
    // The secret file conetent 
    for (int i = 0; i < encInfo->secret_file_size; i++)
    {
        ch=fgetc(encInfo->secret_fptr);
        
        fread(buffer_8,1,8,encInfo->src_image_fptr);
        encode_1byte_to_lsb(ch,buffer_8);                              // passing each character and buffer
        fwrite(buffer_8,1,8,encInfo->output_image_fptr);
    }

    printf(GREEN "\nSecret file encoded successfully !!!\n" RESET);
    return success;
}


/* to copy remaining image bytes from src to output image after encoding */

Status copy_remaining_img_data(EncodeInfo * encInfo)
{
  char ch;
    while(fread(&ch, 1, 1, encInfo->src_image_fptr) == 1)
    {
        fwrite(&ch, 1, 1, encInfo->output_image_fptr);
    }
 return success;   
}


// encoding 4bytes into LSb of image data 

Status encode_4byte_to_lsb(int data, char *buffer_32)
{
 for (int i = 0; i < 32; i++)
 {
    int bit = ((unsigned char)data >> (31 - i)) & 1;
    buffer_32[i] = (buffer_32[i] & ~1) | bit;
 }
}


/* Encode 1 byte into LSB of image data array */
Status encode_1byte_to_lsb(char data,char *buffer_8)
{ 
   // printf("\n\nFor %c \n",data);
    for(int i=0; i<8; i++)
    {
        int bit = ((unsigned char)data >> (7 - i)) & 1;
        buffer_8[i] = (buffer_8[i] & ~1) | bit;
    }
    
}

