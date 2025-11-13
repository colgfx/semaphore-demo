#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MEMORY_SIZE 5
#define THREAD_COUNT 8

sem_t memorySemaphore;
pthread_mutex_t printLock;

void* memoryUser(void* arg) {
    int id = *(int*)arg;

    pthread_mutex_lock(&printLock);
    std::cout << "Process " << id << " is requesting memory...\n";
    pthread_mutex_unlock(&printLock);

    if (sem_trywait(&memorySemaphore) == 0) {
        pthread_mutex_lock(&printLock);
        std::cout << "Process " << id << " allocated memory. Memory is NOT full.\n";
        pthread_mutex_unlock(&printLock);

        sleep(1 + rand() % 3);
        sem_post(&memorySemaphore);

        pthread_mutex_lock(&printLock);
        std::cout << "Process " << id << " released memory.\n";
        pthread_mutex_unlock(&printLock);
    } else {
        pthread_mutex_lock(&printLock);
        std::cout << "Memory is FULL! Process " << id << " must wait.\n";
        pthread_mutex_unlock(&printLock);
        sleep(2);
    }

    return nullptr;
}

int main() {
    srand(time(nullptr));
    pthread_t threads[THREAD_COUNT];
    int ids[THREAD_COUNT];

    sem_init(&memorySemaphore, 0, MEMORY_SIZE);
    pthread_mutex_init(&printLock, nullptr);

    for (int i = 0; i < THREAD_COUNT; ++i) {
        ids[i] = i + 1;
        pthread_create(&threads[i], nullptr, memoryUser, &ids[i]);
        sleep(1);
    }

    for (int i = 0; i < THREAD_COUNT; ++i) {
        pthread_join(threads[i], nullptr);
    }

    sem_destroy(&memorySemaphore);
    pthread_mutex_destroy(&printLock);

    std::cout << "All processes finished.\n";
    return 0;
}
