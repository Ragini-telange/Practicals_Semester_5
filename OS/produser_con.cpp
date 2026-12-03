Producer- Consumer:
#include<stdio.h>
#include<semaphore.h>
#include<pthread.h>

int buffer, count;

pthread_mutex_t (mutex);
pthread_cond_t (cond);
sem_t empty, full;

void *producer( void *args){
	int i;
	for(i=0;i<5;i++){
		sem_wait(&empty);
		pthread_mutex_lock(&mutex);
		
		buffer=i*10;
		count=1;
		
		printf("Producer produced %d\n",buffer);
		pthread_cond_signal(&cond);
		
		pthread_mutex_unlock(&mutex);
		sem_post(&full);
	}
	return NULL;
}

void *consumer(void *args){
	int i, item;
	for(i=0;i<5;i++){
		sem_wait(&full);
		pthread_mutex_lock(&mutex);
		
		while(count==0)
			pthread_cond_wait(&cond,&mutex);
		
		item=buffer;
		count=0;
		
		printf("Consumer consumed:%d\n",item);
		
		pthread_mutex_unlock(&mutex);
		sem_post(&empty);
	}
	return NULL;
}

int main(){
	pthread_t t1, t2;
	pthread_mutex_init(&mutex, NULL);
	pthread_cond_init(&cond, NULL);
	
	sem_init(&empty, 0,1);
	sem_init(&full, 0,0);
	
	pthread_create(&t1, NULL, producer, NULL);
	pthread_create(&t2, NULL, consumer, NULL);
	
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	
	pthread_mutex_destroy(&mutex);
	pthread_cond_destroy(&cond);
	
	sem_destroy(&empty);
	sem_destroy(&full);
}