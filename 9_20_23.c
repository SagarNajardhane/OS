#include<stdio.h> 
#include<stdlib.h> 
#include<pthread.h> 
#include<semaphore.h> 
#include<unistd.h> 
 
#define SIZE 5 
 
int buffer[SIZE]; 
int in = 0, out = 0; 
 
sem_t full, empty; 
pthread_mutex_t mutex; 
 
void* producer(void* args) { 
    for(int i = 0; i < 5; i++) { 
        int item = rand() % 100; 
 
        sem_wait(&empty);             
 
        pthread_mutex_lock(&mutex);     
 
        buffer[in] = item; 
        printf("Produced: %d at index %d\n", item, in); 
        in = (in + 1) % SIZE; 
 
        pthread_mutex_unlock(&mutex);   
 
        sem_post(&full);               
 
        sleep(1); 
    } 
    return NULL; 
} 
 
void* consumer(void* args) { 
    for(int i = 0; i < 5; i++) { 
 
        sem_wait(&full);               
 
        pthread_mutex_lock(&mutex);     
        int item = buffer[out]; 
        printf("Consumed: %d at index %d\n", item, out); 
        out = (out + 1) % SIZE; 
 
        pthread_mutex_unlock(&mutex);   
 
        sem_post(&empty);              
 
        sleep(1); 
    } 
    return NULL; 
} 
 
int main() { 
    pthread_t p1, p2, c1, c2; 
 
    sem_init(&empty, 0, SIZE); 
    sem_init(&full, 0, 0); 
 
    pthread_mutex_init(&mutex, NULL); 
 
    pthread_create(&p1, NULL, producer, NULL); 
    pthread_create(&p2, NULL, producer, NULL); 
    pthread_create(&c1, NULL, consumer, NULL); 
    pthread_create(&c2, NULL, consumer, NULL); 
 
    pthread_join(p1, NULL); 
    pthread_join(p2, NULL); 
    pthread_join(c1, NULL); 
    pthread_join(c2, NULL); 
 
    pthread_mutex_destroy(&mutex); 
    sem_destroy(&empty); 
    sem_destroy(&full); 
 
    return 0; 
} 