#include <stdio.h>
#include <pthread.h>
#define SIZE 5
#define NUM_THREADS 3
int arr[SIZE] = {0, 0, 0, 0, 0};
pthread_mutex_t mutex;
void *addThreadID(void *arg)
{
    int threadID = *(int *)arg;
    pthread_mutex_lock(&mutex);
    printf("Thread %d is modifying the array\n", threadID);

    for (int i = 0; i < SIZE; i++)
    {
        arr[i] += threadID;
    }

    pthread_mutex_unlock(&mutex);
    return NULL;
}
int main()
{
    pthread_t threads[NUM_THREADS];
    int threadID[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);
    printf("Initial array:\n");
    for (int i = 0; i < SIZE; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n\n");
    for (int i = 0; i < NUM_THREADS; i++)
    {
        threadID[i] = i + 1;
        pthread_create(&threads[i],NULL,addThreadID,&threadID[i]);
    }
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }
    printf("\nFinal array:\n");
    for (int i = 0; i < SIZE; i++)
    {
        printf("%d ", arr[i]);
    }
    pthread_mutex_destroy(&mutex);
    return 0;
}
