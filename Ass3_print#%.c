// a1.c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 100

void *thread1(void *arg)
{
    for (int i = 0; i < N; i++)
        printf("#");

     return NULL;
}

void *thread2(void *arg)
{
    for (int i = 0; i < N; i++)
        printf("%%");

     return NULL;
}

int main()
{
    pthread_t t1, t2;

     pthread_create(&t1, NULL, thread1, NULL);
     pthread_create(&t2, NULL, thread2, NULL);

     pthread_join(t1, NULL);
     pthread_join(t2, NULL);

     printf("\nBoth threads completed.\n");

     return 0;
}
