#include "Producer.h"
Producer::Producer(Bounded_Buffer* buffer, int id, int productsCount)
    : buffer(buffer), id(id), productsCount(productsCount) {}
Producer::~Producer() {}
void Producer::produce() {
    for (int i = 0; i < productsCount; i++) {
        std::string fullItem = "";
        std::string item = "";
        int rnd = rand() % 3;
        switch (rnd)
        {
        case SPORTS:
            item = "SPORTS " + std::to_string(numSports++);
            break;
        case NEWS:
            item = "NEWS " + std::to_string(numNews++);
            break;
        case WEATHER:
            item = "WEATHER " + std::to_string(numWeather++);
            break;
        }
        fullItem = "Producer " + std::to_string(id) + " " + item;
        buffer->insert(fullItem);
    }
    buffer->insert("DONE");
}