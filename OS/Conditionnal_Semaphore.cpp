
#include <iostream>
#include <pthread.h>
using namespace std;

pthread_mutex_t lock;
pthread_cond_t condition;

int data_ready = 0;
int data;

void* consumer(void* arg)
{
    pthread_mutex_lock(&lock);

    while(!data_ready)
    {
        pthread_cond_wait(&condition, &lock);
    }

    cout << "Consumer received data: " << data << endl;

    pthread_mutex_unlock(&lock);

    return NULL;
}

void* producer(void* arg)
{
    int value;

    cout << "Enter data to produce: ";
    cin >> value;

    pthread_mutex_lock(&lock);

    data = value;
    data_ready = 1;

    cout << "Producer generated data: " << data << endl;

    pthread_cond_signal(&condition);

    pthread_mutex_unlock(&lock);

    return NULL;
}

int main()
{
    pthread_t producer_thread, consumer_thread;

    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&condition, NULL);

    pthread_create(&consumer_thread, NULL, consumer, NULL);
    pthread_create(&producer_thread, NULL, producer, NULL);

    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    pthread_cond_destroy(&condition);
    pthread_mutex_destroy(&lock);

    return 0;
}
