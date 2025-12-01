#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

using namespace std;

#define SIZE 5

int buffer[SIZE];
int inPos = 0, outPos = 0;

sem_t emptySlots;
sem_t fullSlots;
pthread_mutex_t mtx;

void* producer(void* arg) {
    int id = *((int*)arg);

    for (int i = 1; i <= 5; i++) {

        sem_wait(&emptySlots);

        pthread_mutex_lock(&mtx);
        buffer[inPos] = i;
        cout << "Producer " << id << " produced " << i
             << " at index " << inPos << endl;
        inPos = (inPos + 1) % SIZE;
        pthread_mutex_unlock(&mtx);

        sem_post(&fullSlots);

        sleep(1);
    }

    return NULL;
}

void* consumer(void* arg) {
    int id = *((int*)arg);

    for (int i = 1; i <= 5; i++) {

        sem_wait(&fullSlots);

        pthread_mutex_lock(&mtx);
        int item = buffer[outPos];
        cout << "Consumer " << id << " consumed " << item
             << " from index " << outPos << endl;
        outPos = (outPos + 1) % SIZE;
        pthread_mutex_unlock(&mtx);

        sem_post(&emptySlots);

        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t p, c;
    int p_id = 1, c_id = 1;

    sem_init(&emptySlots, 0, SIZE);
    sem_init(&fullSlots, 0, 0);
    pthread_mutex_init(&mtx, NULL);

    pthread_create(&p, NULL, producer, &p_id);
    pthread_create(&c, NULL, consumer, &c_id);

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    sem_destroy(&emptySlots);
    sem_destroy(&fullSlots);
    pthread_mutex_destroy(&mtx);

    return 0;
}
