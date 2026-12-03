#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#define N 4
#define M 1000000
long long counter =0;
pthread_mutex_t mutex;
pthread_spinlock_t spinlock;
int mode;
void *increment(void *arg){
	for(int i=0;i<M;i++){
		if(mode==1){
			counter++;
		}
		else if(mode==2){
			pthread_mutex_lock(&mutex);
			counter++;
			pthread_mutex_unlock(&mutex);
		}
		else if(mode ==3){
			pthread_spin_lock(&spinlock);
			counter++;
			pthread_spin_unlock(&spinlock);
		}
	}
	return NULL;
}
int main(){
	pthread_t threads[N];
	printf("Choose the mode: 1, 2 or 3\n");
	scanf("%d", &mode);
	if(mode<1 ||mode>3){
		printf("Nope");
		return 1;
	}
	if(mode==2){
		pthread_mutex_init(&mutex, NULL);
	}
	if(mode==3){
		pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);
	}
	for(int i=0;i<N;i++){
		pthread_create(&threads[i],NULL,increment,NULL);
	}
	for (int i=0;i<N;i++){
		pthread_join(threads[i],NULL);
	}
	printf("Expected: %lld\n", (long long)N*M);
	printf("Acutal:   %lld\n", counter);
	if(mode==2)
		pthread_mutex_destroy(&mutex);
	if(mode==3)
		pthread_spin_destroy(&spinlock);
	return 0;
}


