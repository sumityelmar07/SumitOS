#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void heapify(int a[], int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int temp;

     if (left < n && a[left] > a[largest])
         largest = left;

     if (right < n && a[right] > a[largest])
         largest = right;

     if (largest != i)
     {
         temp = a[i];
         a[i] = a[largest];
         a[largest] = temp;

         heapify(a, n, largest);
     }
}

void heapSort(int a[], int n)
{
    int i, temp;

     for (i = n / 2 - 1; i >= 0; i--)
         heapify(a, n, i);

     for (i = n - 1; i > 0; i--)
     {
         temp = a[0];
         a[0] = a[i];
         a[i] = temp;

         heapify(a, i, 0);
     }
}

int main()
{
    int a[10];
    int i;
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
         printf("Child Process\n");
         printf("Child PID = %d\n", getpid());
           printf("Parent PID = %d\n", getppid());

           printf("Generating random numbers...\n");

           srand(getpid());

           for (i = 0; i < 10; i++)
               a[i] = rand() % 100;

           printf("Before Heap Sort: ");
           for (i = 0; i < 10; i++)
               printf("%d ", a[i]);

           printf("\n");

           sleep(5);

           heapSort(a, 10);

           printf("After Heap Sort: ");
           for (i = 0; i < 10; i++)
               printf("%d ", a[i]);

           printf("\n");
           printf("Child Process Completed\n");
    }
    else
    {
           // Parent process
           printf("Parent Process\n");
           printf("Parent PID = %d\n", getpid());

           printf("Parent is terminating...\n");

           exit(0);
    }

    return 0;
}
