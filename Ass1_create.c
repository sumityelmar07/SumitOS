#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main()
{
    //create a new file or open it
    //if it exits (write-only access)
    //file permissions: rw-r-r--
     int fd = creat("newfile.txt", 0644);

     if(fd == -1)
     {
         perror("error creating file");
         return 1;
     }

     //file was successfully created
     printf("fle 'newfile.txt' created successfully \n file descriptor: %d \n", fd);

     //close the file descriptor
     close(fd);
     return 0;
}
