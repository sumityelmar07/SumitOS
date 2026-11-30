#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int stack[5];
int top = -1;

pthread_mutex_t lock;
pthread_cond_t full, empty;

void *producer(void *arg)
{
    int i, num;
    for (i = 0; i < 10; i++)
    {
        pthread_mutex_lock(&lock);

         while (top == 4)
         {
             printf("Stack is FULL. Producer waiting\n");
             pthread_cond_wait(&full, &lock);
         }

         num = rand() % 31;
         stack[++top] = num;

         printf("Produced: %d\n", num);

         pthread_cond_signal(&empty);
         pthread_mutex_unlock(&lock);
     }
     return NULL;
}

void *consumer(void *arg)
{
    int i, num;
    for (i = 0; i < 10; i++)
    {
        pthread_mutex_lock(&lock);

         while (top == -1)
         {
             printf("Stack is EMPTY. Consumer waiting\n");
             pthread_cond_wait(&empty, &lock);
         }

         num = stack[top--];
         printf("Consumed: %d\n", num);
         pthread_cond_signal(&full);
         pthread_mutex_unlock(&lock);
     }
     return NULL;
}
int main()
{
    pthread_t p, c;

    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&full, NULL);
    pthread_cond_init(&empty, NULL);

    srand(1);

    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&full);
    pthread_cond_destroy(&empty);
    return 0;
}
