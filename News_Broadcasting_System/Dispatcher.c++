#include "Dispatcher.h"
Dispatcher::Dispatcher(std::vector<Bounded_Buffer*> producersBuffers, int numProducers,
                       Bounded_Buffer* SportsBuffer, Bounded_Buffer* NewsBuffer,
                       Bounded_Buffer* WeatherBuffer)
    : producersBuffers(producersBuffers), numProducers(numProducers),
      SportsBuffer(SportsBuffer), NewsBuffer(NewsBuffer), WeatherBuffer(WeatherBuffer) {}
Dispatcher::~Dispatcher() {}
void Dispatcher::dispatch() {
    int doneProducers = 0;
    while (doneProducers < numProducers) {
        for (int i = 0; i < producersBuffers.size(); i++) {
             if (producersBuffers[i]->isEmpty()) {
                continue;
            }
            std::string item = producersBuffers[i]->remove();
            if (item == "DONE") {
                doneProducers++;
                producersBuffers.erase(producersBuffers.begin() + i);
                i--; 
                continue;
            }
            if (item.find("SPORTS") != std::string::npos) {
                SportsBuffer->insert(item);
            } else if (item.find("NEWS") != std::string::npos) {
                NewsBuffer->insert(item);
            } else if (item.find("WEATHER") != std::string::npos) {
                WeatherBuffer->insert(item);
            }
        }
    }
    SportsBuffer->insert("DONE");
    NewsBuffer->insert("DONE");
    WeatherBuffer->insert("DONE");
}
     