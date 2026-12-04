#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define N 4
#define M 100000

long long balance = 0;

pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

int mode;       
int long_cs;   

void *deposit(void *arg)
{
    for (int i = 0; i < M; i++)
    {
        if (mode == 1)
            pthread_mutex_lock(&mutex);
        else
            pthread_spin_lock(&spinlock);

        balance++;

        if (long_cs)
            usleep(100);

        if (mode == 1)
            pthread_mutex_unlock(&mutex);
        else
            pthread_spin_unlock(&spinlock);
    }

    return NULL;
}

void *withdraw(void *arg)
{
    for (int i = 0; i < M; i++)
    {
        if (mode == 1)
            pthread_mutex_lock(&mutex);
        else
            pthread_spin_lock(&spinlock);

        balance--;

        if (long_cs)
            usleep(100);

        if (mode == 1)
            pthread_mutex_unlock(&mutex);
        else
            pthread_spin_unlock(&spinlock);
    }

    return NULL;
}

int main(int argc, char *argv[])
{
    pthread_t threads[N];

    if (argc != 3)
    {
        printf("Usage: ./bank <mutex|spin> <short|long>\n");
        return 1;
    }

    if (strcmp(argv[1], "mutex") == 0)
        mode = 1;
    else if (strcmp(argv[1], "spin") == 0)
        mode = 2;
    else
    {
        printf("Invalid mode!\n");
        return 1;
    }

    if (strcmp(argv[2], "short") == 0)
        long_cs = 0;
    else if (strcmp(argv[2], "long") == 0)
        long_cs = 1;
    else
    {
        printf("Invalid critical section!\n");
        return 1;
    }

    if (mode == 1)
        pthread_mutex_init(&mutex, NULL);
    else
        pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);


    for (int i = 0; i < N / 2; i++)
        pthread_create(&threads[i], NULL, deposit, NULL);


    for (int i = N / 2; i < N; i++)
        pthread_create(&threads[i], NULL, withdraw, NULL);


    for (int i = 0; i < N; i++)
        pthread_join(threads[i], NULL);

    printf("Final balance: %lld\n", balance);

    if (mode == 1)
        pthread_mutex_destroy(&mutex);
    else
        pthread_spin_destroy(&spinlock);

    return 0;
}
