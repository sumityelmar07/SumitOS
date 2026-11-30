#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void bubbleSort(int a[], int n)
{
    int i, j, temp;

     for (i = 0; i < n - 1; i++)
     {
         for (j = 0; j < n - i - 1; j++)
         {
             if (a[j] > a[j + 1])
             {
                 temp = a[j];
                 a[j] = a[j + 1];
                 a[j + 1] = temp;
             }
         }
     }
}

void insertionSort(int a[], int n)
{
    int i, j, key;

     for (i = 1; i < n; i++)
     {
         key = a[i];
         j = i - 1;

            while (j >= 0 && a[j] > key)
            {
                a[j + 1] = a[j];
                j--;
            }

            a[j + 1] = key;
    }
}

void display(int a[], int n)
{
    int i;

    for (i = 0; i < n; i++)
        printf("%d ", a[i]);

    printf("\n");
}

int main()
{
    int n, i;
    int a[100];
    pid_t pid;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");

    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);

    pid = fork();

    if (pid < 0)
    {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0)
    {
        // Child process
        insertionSort(a, n);

           printf("\nChild Process\n");
           printf("Insertion Sort: ");
           display(a, n);
    }
    else
    {
           // Parent process
           bubbleSort(a, n);

           printf("\nParent Process\n");
           printf("Bubble Sort: ");
           display(a, n);

           wait(NULL);

           printf("Child process completed.\n");
    }

    return 0;
}
