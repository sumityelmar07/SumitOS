#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int a[3][3];
int sum[3];

void *rowsum(void *arg)
{
    int row = *(int *)arg;
    int j;
    sum[row] = 0;
    for (j = 0; j < 3; j++)
    {
        sum[row] = sum[row] + a[row][j];
    }
    return NULL;
}

int main()
{
    pthread_t t[3];
    int i, j;
    int row[3];

    // Generate random matrix
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            a[i][j] = rand() % 20 + 1;
        }
    }

    // Display matrix
    printf("Matrix:\n");

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            printf("%d\t", a[i][j]);
        }
        printf("\n");
    }

    // Create threads
    for (i = 0; i < 3; i++)
    {
        row[i] = i;
        pthread_create(&t[i], NULL, rowsum, &row[i]);
    }

    // Wait for threads
    for (i = 0; i < 3; i++)
    {
        pthread_join(t[i], NULL);
    }

    // Display row sums
    printf("\nRow-wise Sum:\n");

    for (i = 0; i < 3; i++)
    {
        printf("Row %d Sum = %d\n", i + 1, sum[i]);
    }

    return 0;
}
