#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main()
{
    //close stdout
    close(1);

    // open a new file. if stdout(fd = 1) was closed, the new file will get fd = 1
    int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if(fd == -1)
    {
        perror("failed to open file");
        return EXIT_FAILURE;
    }

    //NOW , CHECK IF PRINTF WRITES TO THE FILE INSTEAD OF THE CONSOLE
    printf("this will be written to the file 'output.txt'\n");
    fflush(stdout);

    //CLOSE THE FILE
    close(fd);

    return 0;
}
