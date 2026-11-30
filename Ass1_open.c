#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

extern int errno;
int main()
{
    //if file does not have in directory
    //then the file foo.txt is created
    int fd = open("foo.txt", O_RDONLY | O_CREAT);
    printf("file descriptor of foo.txt is = %d\n", fd);

    if (fd == -1)
    {
        //print which type of error have in a code
        printf("error number %d \n", errno);

        //print program detail "success or failure"
        perror("program");
    }
    return 0;
}
