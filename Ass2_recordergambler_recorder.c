#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main(int argc, char *argv[])
{
    int p;
    int n;
    int verbose = 0;

    int success = 0;
    int failure = 0;

    int running = 0;
    int completed = 0;

    int status;
    pid_t pid;

    if (argc < 3 || argc > 4)
    {
        printf("Usage: ./recorder percentage number_of_processes [-v]\n");
        return 1;
    }

    p = atoi(argv[1]);
    n = atoi(argv[2]);

    if (argc == 4 && strcmp(argv[3], "-v") == 0)
        verbose = 1;

    while (completed < n)
    {
        while (running < 5 && completed + running < n)
        {
            pid = fork();

            if (pid < 0)
            {
                perror("fork failed");
                return 1;
            }

            if (pid == 0)
            {
                char pStr[20];

                  sprintf(pStr, "%d", p);

                  execl("./gambler", "gambler", pStr, NULL);

                  perror("exec failed");
                  exit(1);
            }

            if (verbose)
                printf("Started child PID = %d\n", pid);

            running++;
        }

        pid = wait(&status);

        if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
             success++;
        else
             failure++;

        running--;
        completed++;
    }

   printf("\nTotal processes = %d\n", n);
   printf("Success = %d\n", success);
   printf("Failure = %d\n", failure);

   printf("Success percentage = %.2f%%\n",
          (success * 100.0) / n);

   printf("Failure percentage = %.2f%%\n",
          (failure * 100.0) / n);

   return 0;
}
