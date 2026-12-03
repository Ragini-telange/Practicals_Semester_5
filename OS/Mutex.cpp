
#include <iostream>
#include <pthread.h>
using namespace std;

int counter = 0;
int iterations;
pthread_mutex_t lock;

void* increment(void* arg)
{
    for(int i = 0; i < iterations; i++)
    {
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
    }

    return NULL;
}

int main()
{
    int n;

    cout << "Enter number of threads: ";
    cin >> n;

    cout << "Enter increments per thread: ";
    cin >> iterations;

    if(n <= 0 || iterations <= 0)
    {
        cout << "Invalid input.";
        return 1;
    }

    pthread_t threads[n];

    pthread_mutex_init(&lock, NULL);

    for(int i = 0; i < n; i++)
    {
        pthread_create(&threads[i], NULL, increment, NULL);
    }

    for(int i = 0; i < n; i++)
    {
        pthread_join(threads[i], NULL);
    }

    cout << "Final counter: " << counter << endl;

    pthread_mutex_destroy(&lock);

    return 0;
}
