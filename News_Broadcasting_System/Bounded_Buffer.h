#ifndef BOUNDED_BUFFER_H
#define BOUNDED_BUFFER_H
#include <vector>
#include <string>
#include <semaphore.h>
#include <pthread.h>

class Bounded_Buffer {
private:
    std::vector<std::string> buffer;          
    int size;
    pthread_mutex_t mutex;         
    sem_t ifAvailable;      
    sem_t ifUnavailable;    
public:
    Bounded_Buffer(int size);
    ~Bounded_Buffer();
    void insert(const std::string& item);
    std::string remove();
};
#endif