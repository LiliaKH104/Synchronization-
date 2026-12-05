#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#define K 3
#define N 6
sem_t printers;
pthread_mutex_t mutex;
int currently_printing=0;
void* print_job(void* arg){
	int id=*(int*)arg;
	sem_wait(&printers);
	pthread_mutex_lock(&mutex);
	currently_printing++;
	printf("P:  Thread %d is printing\n          %d printing\n",id, currently_printing);
	pthread_mutex_unlock(&mutex);
	sleep(2);
	pthread_mutex_lock(&mutex);
	currently_printing--;
	printf("F:  Thread %d finished\n          %d finishing\n", id, currently_printing);
	pthread_mutex_unlock(&mutex);
	sem_post(&printers);
	return NULL;
}
int main(){
	pthread_t threads[N];
	int ids[N];
	sem_init(&printers, 0,K);
	pthread_mutex_init(&mutex,NULL);
	for(int i=0;i<N;i++){
		ids[i]=i+1;
		pthread_create(&threads[i],NULL,print_job,&ids[i]);
	}
	for(int i=0;i<N;i++){
		pthread_join(threads[i],NULL);
	}
	sem_destroy(&printers);
	pthread_mutex_destroy(&mutex);
	printf("\nAll prc\n");
	return 0;
}
