
#include<iostream>
#include<pthread.h>
#include<queue>
using namespace std;

queue<int> tasks;
pthread_mutex_t lock;

void* worker(void* arg)
{
    int id = *(int*)arg;

    while(true)
    {
        pthread_mutex_lock(&lock);

        if(tasks.empty())
        {
            pthread_mutex_unlock(&lock);
            break;
        }

        int task = tasks.front();
        tasks.pop();

        pthread_mutex_unlock(&lock);

        cout << "Worker " << id
             << " executing task " << task << endl;
    }

    return NULL;
}

int main()
{
    int n, t;

    cout << "Enter number of worker threads: ";
    cin >> n;

    cout << "Enter number of tasks: ";
    cin >> t;

    if(n <= 0 || n > 100 || t <= 0)
    {
        cout << "Invalid input";
        return 1;
    }

    pthread_t threads[100];
    int ids[100];

    pthread_mutex_init(&lock, NULL);

    for(int i = 1; i <= t; i++)
    {
        tasks.push(i);
    }

    for(int i = 0; i < n; i++)
    {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, worker, &ids[i]);
    }

    for(int i = 0; i < n; i++)
    {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);

    cout << "All tasks completed" << endl;

    return 0;
}
