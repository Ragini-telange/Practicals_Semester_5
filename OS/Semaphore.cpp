
#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

sem_t printer;

void* print_job(void* arg)
{
    int id = *(int*)arg;
    sem_wait(&printer);
    cout << "Thread " << id << " is using the resource." << endl;
    sleep(2);
    cout << "Thread " << id << " finished." << endl;
    sem_post(&printer);

    return NULL;
}

int main()
{
    int n, limit;

    cout << "Enter number of threads: ";
    cin >> n;

    cout << "Enter maximum simultaneous users: ";
    cin >> limit;

    if(n <= 0 || limit <= 0)
    {
        cout << "Invalid input.";
        return 1;
    }

    pthread_t threads[n];
    int ids[n];

    sem_init(&printer, 0, limit);

    for(int i = 0; i < n; i++)
    {
        ids[i] = i + 1;

        pthread_create(&threads[i], NULL, print_job, &ids[i]);
    }

    for(int i = 0; i < n; i++)
    {
        pthread_join(threads[i], NULL);
    }
    

    sem_destroy(&printer);

    return 0;
}
