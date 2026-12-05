#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#define BUFFER_SIZE 8
#define P 2
#define C 3
#define K 5
int buffer[BUFFER_SIZE];
int in_pos=0;
int out_pos=0;
sem_t empty_slots;
sem_t full_slots;
pthread_mutex_t mutex;
void* producer(void* arg){
	int id=*(int*)arg;
	for(int i=0;i<K;i++){
		int item=id*100+i;
		sem_wait(&empty_slots);
		pthread_mutex_lock(&mutex);
		buffer[in_pos]=item;
		printf("Producer %d produced: %d\n", id, item);
		in_pos=(in_pos+1)%BUFFER_SIZE;
		pthread_mutex_unlock(&mutex);
		sem_post(&full_slots);
	}
	return NULL;
}

void *consumer(void* arg){
	int id=*(int*)arg;
	while(1){
		sem_wait(&full_slots);
		pthread_mutex_lock(&mutex);
		int item=buffer[out_pos];
		out_pos=(out_pos+1)%BUFFER_SIZE;
		pthread_mutex_unlock(&mutex);
		sem_post(&empty_slots);
		if(item==-1){
			printf("Vsyo %d",id);
			break;
		}
		printf("Consumer %d consumed: %d\n", id, item);
	}
	return NULL;
}
int main(){
	pthread_t producers[P];
	pthread_t consumers[C];
	int producer_ids[P];
	int consumer_ids[C];
	sem_init(&empty_slots,0,BUFFER_SIZE);
	sem_init(&full_slots,0,0);
	pthread_mutex_init(&mutex,NULL);
	for(int i=0;i<C;i++){
		consumer_ids[i]=i+1;
		pthread_create(&consumers[i],NULL,consumer,&consumer_ids[i]);
	}
	for(int i=0;i<P;i++){
		producer_ids[i]=i+1;
		pthread_create(&producers[i],NULL,producer,&producer_ids[i]);
	}
	for(int i=0;i<P;i++){
		pthread_join(producers[i],NULL);
	}
	for(int i=0;i<C;i++){
		sem_wait(&empty_slots);
		pthread_mutex_lock(&mutex);
		buffer[in_pos]=-1;
		in_pos=(in_pos+1)%BUFFER_SIZE;
		pthread_mutex_unlock(&mutex);
		sem_post(&full_slots);
	}
	for(int i=0;i<C;i++){
		pthread_join(consumers[i],NULL);
	}
	sem_destroy(&empty_slots);
	sem_destroy(&full_slots);
	pthread_mutex_destroy(&mutex);
	printf("\n All vsyo\n");
	return 0;
}


