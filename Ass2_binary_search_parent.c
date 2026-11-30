#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main()
{
    int a[50], n, i, j, temp, key;
    pid_t pid;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter array elements:\n");
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);

    // Bubble Sort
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

    printf("Sorted array: ");
    for (i = 0; i < n; i++)
        printf("%d ", a[i]);

    printf("\nEnter element to search: ");
    scanf("%d", &key);

    pid = fork();

    if (pid == 0)
    {
        char *args[55];
        char num[50][12];

        args[0] = "./child";

        for (i = 0; i < n; i++)
        {
            sprintf(num[i], "%d", a[i]);
            args[i + 1] = num[i];
        }

        sprintf(num[n], "%d", key);
        args[n + 1] = num[n];
        args[n + 2] = NULL;

        execve("./child", args, NULL);

        perror("execve failed");
        exit(1);
    }
    else if (pid < 0)
    {
        printf("Fork failed\n");
    }

    return 0;
}



// how to run
// gcc child.c -o child
// gcc parent.c -o parent
// ./parent
