#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    int p;
    int randomNumber;

     if (argc != 2)
     {
          printf("Usage: ./gambler percentage\n");
          return 1;
     }
     p = atoi(argv[1]);
     srand(time(NULL) ^ getpid());
     randomNumber = rand() % 100;
     if (randomNumber < p)
     {
          printf("SUCCESS\n");
          return 0;
     }
     else
     {
          printf("FAILURE\n");
          return 1;
     }
}
