#ifndef PRODUCER_H
#define PRODUCER_H
#include <string>
#include <cstdlib>
#include "Bounded_Buffer.h"

typedef enum {
    SPORTS,
    NEWS,
    WEATHER
} Product;

class Producer {
private:
    Bounded_Buffer* buffer;  
    int id;                  
    int productsCount;  
    int numSports = 0;
    int numNews = 0;
    int numWeather = 0;

public:   
    Producer(Bounded_Buffer* buffer, int id, int productsCount);
    ~Producer();
    void produce();    
};
#endif