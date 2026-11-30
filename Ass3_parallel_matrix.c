#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#define M 3
#define N 3
#define P 3
int A[M][N];
int B[N][P];
int C[M][P];
void *multiplyRow(void *arg)
{
    int row = *(int *)arg;
    for (int j = 0; j < P; j++)
    {
        C[row][j] = 0;
        for (int k = 0; k < N; k++)
        {
             C[row][j] += A[row][k] * B[k][j];
        }
    }
    printf("Thread %d calculated Row %d\n", row + 1, row + 1);
    return NULL;
}
void printMatrix(int matrix[][P], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
             printf("%d\t", matrix[i][j]);
        }
        printf("\n");
    }
}
int main()
{
  pthread_t threads[M];
  int row[M];
  srand(time(NULL));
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
  printf("Matrix A:\n");
  printMatrix(A, M, N);
  printf("\nMatrix B:\n");
  printMatrix(B, N, P);
  for (int i = 0; i < M; i++)
  {
      row[i] = i;
      pthread_create(
          &threads[i],
          NULL,
          multiplyRow,
          &row[i]
      );
  }
  for (int i = 0; i < M; i++)
  {
      pthread_join(threads[i], NULL);
  }
  printf("\nResult Matrix C = A x B:\n");
  printMatrix(C, M, P);
  return 0;
}
