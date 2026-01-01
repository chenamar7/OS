#ifndef DISPATCHER_H
#define DISPATCHER_H

#include <vector>
#include "Bounded_Buffer.h"
class Dispatcher {
private:
    std::vector<Bounded_Buffer*> producersBuffers;
    int numProducers;
    Bounded_Buffer* SportsBuffer;
    Bounded_Buffer* NewsBuffer;
    Bounded_Buffer* WeatherBuffer;
public:
    Dispatcher(std::vector<Bounded_Buffer*> producersBuffers, int numProducers,
               Bounded_Buffer* SportsBuffer, Bounded_Buffer* NewsBuffer,
               Bounded_Buffer* WeatherBuffer);
    ~Dispatcher();
    void dispatch();
};
#endif