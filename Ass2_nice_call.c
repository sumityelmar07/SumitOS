#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>

int main()
{
    pid_t pid;
    pid = fork();

     if (pid < 0)
     {
         perror("fork failed");
         exit(1);
     }
     else if (pid == 0)
     {
         // Child process
         printf("I am Child Process\n");
            printf("Child PID = %d\n", getpid());

            errno = 0;                   // clear errno before the call
            int ret = nice(-5);          // try to raise priority (lower nice value)

            if (ret == -1 && errno != 0)
            {
                 perror("nice failed");
            }
            else
            {
                 printf("Child priority increased, new nice value = %d\n", ret);
            }
     }
     else
     {
            // Parent process
            printf("I am Parent Process\n");
            printf("Parent PID = %d\n", getpid());
            printf("Child PID = %d\n", pid);
     }

     return 0;
}
