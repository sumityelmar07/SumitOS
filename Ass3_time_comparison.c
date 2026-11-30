#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#define M 500
#define N 500
#define P 500
#define NUM_THREADS M
int A[M][N];
int B[N][P];
long long C_parallel[M][P];
long long C_sequential[M][P];
struct ThreadData
{
    int row;
};
double getTime()
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1000000.0;
}
void sequentialMultiply()
{
    for (int i = 0; i < M; i++)
    {
        for (int j = 0; j < P; j++)
        {
            C_sequential[i][j] = 0;

            for (int k = 0; k < N; k++)
            {
                C_sequential[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}
void *multiplyRow(void *arg)
{
    struct ThreadData *data = (struct ThreadData *)arg;
    int row = data->row;
    double startTime, endTime;
    startTime = getTime();
    for (int j = 0; j < P; j++)
    {
        C_parallel[row][j] = 0;
        for (int k = 0; k < N; k++)
        {
            C_parallel[row][j] += A[row][k] * B[k][j];
        }
    }
    endTime = getTime();
    printf("Thread %d : %.6f seconds\n",
           row + 1,
           endTime - startTime);

    return NULL;
}
int main()
{
    pthread_t threads[NUM_THREADS];
    struct ThreadData data[NUM_THREADS];
    double startTime, endTime;
    double sequentialTime, parallelTime;
    srand(10);
    for (int i = 0; i < M; i++)
    {
        for (int j = 0; j < N; j++)
        {
            A[i][j] = rand() % 20 + 1;
        }
    }
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < P; j++)
        {
            B[i][j] = rand() % 20 + 1;
        }
    }
    printf("\nStarting Sequential Matrix Multiplication...\n");
    startTime = getTime();
    sequentialMultiply();
    endTime = getTime();
    sequentialTime = endTime - startTime;
    printf("Sequential Time = %.6f seconds\n",
           sequentialTime);
    printf("\nStarting Parallel Matrix Multiplication...\n");
    startTime = getTime();
    for (int i = 0; i < NUM_THREADS; i++)
    {
        data[i].row = i;
        pthread_create(
            &threads[i],
            NULL,
            multiplyRow,
            &data[i]
       );
   }
   for (int i = 0; i < NUM_THREADS; i++)
   {
       pthread_join(threads[i], NULL);
   }
   endTime = getTime();
   parallelTime = endTime - startTime;
   printf("\nParallel Time = %.6f seconds\n",
          parallelTime);
   printf("\n-----------------------------\n");
   printf("Performance Comparison\n");
   printf("-----------------------------\n");
   printf("Sequential Time : %.6f seconds\n",
          sequentialTime);
   printf("Parallel Time   : %.6f seconds\n",
          parallelTime);
   if (parallelTime < sequentialTime)
   {
       printf("Parallel program is faster.\n");

          printf("Speedup = %.2fx\n",
                 sequentialTime / parallelTime);
   }
   else
   {
       printf("Sequential program is faster.\n");
   }
   return 0;
}
