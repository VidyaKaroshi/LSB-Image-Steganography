#include<stdio.h>
#include <unistd.h>
#include <string.h>

#define PINK    "\033[0;35m" // Magenta/Pink
#define PURPLE  "\033[0;35m"
#define RESET   "\033[0m"


void design_function(void)
{
   
    printf(PURPLE"Encoding the data");

    for(int i = 0; i < 5; i++)
    {
        printf(" . ");
        fflush(stdout);   // print immediately
        usleep(500000);   // 0.5 seconds
    }

    printf("\n"RESET);
    
}

void design_decode(void)
{
     printf("\n");
  printf(PURPLE"Decoding the data");

    for(int i = 0; i < 5; i++)
    {
        printf(" . ");
        fflush(stdout);   // print immediately
        usleep(500000);   // 0.5 seconds
    }

    printf("\n"RESET);
    
}

void valide_design(void)
{
    printf("\n");
    printf(PINK"Validating");

    for(int i = 0; i < 5; i++)
    {
        printf(" . ");
        fflush(stdout);   // print immediately
        usleep(500000);   // 0.5 seconds
    }

    printf("\n"RESET);

}
