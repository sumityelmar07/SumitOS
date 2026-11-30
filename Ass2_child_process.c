#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
    pid_t pid;
    pid = fork();

     if (pid < 0) {
         perror("fork failed");
         exit(1);
     }
     else if (pid == 0) {
         // Child process
         printf("I am Child Process\n");
         printf("Child PID = %d\n", getpid());
     }
     else {
         // Parent process
         printf("I am Parent Process\n");
         printf("Parent PID = %d\n", getpid());
         printf("Child PID = %d\n", pid);
     }

     return 0;
}
