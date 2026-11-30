#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
    char c;
    //assume both files already exits.....
    int fd1 = open("sample.txt", O_RDONLY, 0);
    int fd2 = open("foobar.txt", O_RDONLY, 0);

    read(fd1, &c, 1);
    read(fd2, &c, 1);

    printf("c = %c\n", c);
    exit(0);
}
