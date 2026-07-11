/*
Name  : Vidya Karoshi
Date  : 21-05-2026 
Description :
          1. This Stenography project is used to hide secret data inside an image file securely.
          2. It is developed using the C programming language and follows the LSB (Least Significant Bit) technique.
          3. The project allows users to encode secret messages or files into a BMP image without changing the visible 
            quality of the image.
          4. During decoding, the hidden information is extracted back from the image accurately.
          5. This project improves data security by keeping confidential information hidden from 3rd person.
          6. File handling, bitwise operations, and string manipulation concepts are used in the implementation.

*/


#include <stdio.h>
#include "encode.h"
#include<string.h>
#include "decode.h"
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

Opr_type check_operation(char *option)
{
    if(strcmp(option , "-e") ==0)
    {
        return encode;
    }
    else if (strcmp(option , "-d") ==0)
    {
        return decode;
    }
    else
    {
        printf(RED"\nError: Invalid argument, Please enter valid arguments\n1. ./a.out -e <source.bmp> <secret_file> <outfile.bmp>(optional)\n2. ./a.out -d <output.bmp> <secret_file>(optioanal)\n\n" RESET);
       return unsupported;
    }
    
}

int main(int argc, char *argv[])
{

    EncodeInfo encInfo;
    DecodeInfo decInfo;
    if( argc == 1 )
    {
	// print -> Error + usage msg
    printf(RED "Error: Invalid argument, Please enter valid arguments\n1. ./a.out -e <source.bmp> <secret_file> <outfile.bmp>\n2. ./a.out -d <output.bmp> <secret_file>(optioanal)\n" RESET);
	return 0;
    }

    int opr = check_operation(argv[1]);

    if( opr == encode )
    {
        if(argc >=4 && argc <=5)
        {
            if(validate_encode_args(argv, &encInfo,argc) == success)
            {
              
                if(do_encoding( &encInfo) == success)
                {
                    design_function();
                    printf(BPURPLE "\n\n\tEncoded successfully 🎉\n\n" RESET);
                }
                else
                {
                    printf(PINK "Operation failed \n" RESET);
                }
            }
          
        }
	    else if( argc < 4 || argc > 5 )
	    {
	    // print -> Error + usage msg
        printf(RED "Error : Invalid argument, Please enter valid arguments\n1. ./a.out -e <source.bmp> <secret_file> <outfile.bmp>\n \n" RESET);
	    return 0;
	    }
    
    }
    else if( opr == decode )
    {
	if( argc < 3 || argc > 4 )	
	{
	    printf(RED "\nError : Invalid arguments\nPlease Enter valid argument more then 2 arguments\n\n" RESET);
	    return 0;
	}
    
    else
    {
	  int res1= validate_decode_args(argv,&decInfo,argc);

      if(res1==failure)
      {
        printf(RED "Please enter valid arguments\n1. ./a.out -d <output.bmp> <secret_file>(optioan)\n\n" RESET);
        return -1;
      }

      else if(res1==success)
      {
        
        printf( BLUE "\nDecoding is started !!\n" RESET);
        int res2 =do_decoding(&decInfo);

        if(res2 == success)
        {
            design_decode();
            printf(BPURPLE "\n\n\tDecoded sccuessfully 🎉\n\n" RESET);
            return 0;
        }
        else
        {
            printf(PINK "Decoded is failed\n" RESET);
            return -1;
        }

      }
    }
       
    }
    return 0;
}
