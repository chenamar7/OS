#include "Bounded_Buffer.h"

Bounded_Buffer::Bounded_Buffer(int size) : size(size) {
    pthread_mutex_init(&mutex, NULL);
    sem_init(&ifAvailable, 0, size);
    sem_init(&ifUnavailable, 0, 0);
}

Bounded_Buffer::~Bounded_Buffer() {
    pthread_mutex_destroy(&mutex);
    sem_destroy(&ifAvailable);
    sem_destroy(&ifUnavailable);
}

void Bounded_Buffer::insert(const std::string& item) {
    sem_wait(&ifAvailable);  
    pthread_mutex_lock(&mutex);  
    buffer.push_back(item);       
    pthread_mutex_unlock(&mutex); 
    sem_post(&ifUnavailable);  
}

std::string Bounded_Buffer::remove() {
    std::string item;
    sem_wait(&ifUnavailable); 
    pthread_mutex_lock(&mutex); 
    item = buffer.front();
    buffer.erase(buffer.begin()); 
    pthread_mutex_unlock(&mutex); 
    sem_post(&ifAvailable); 
    return item; 
}

