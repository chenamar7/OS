#include "ScreenManager.h"
ScreenManager::ScreenManager(Bounded_Buffer* inBuffer) : inBuffer(inBuffer) {}
ScreenManager::~ScreenManager() {}
void ScreenManager::display() {
   int doneCount = 0;
    while (doneCount < 3) { 
        std::string item = inBuffer->remove();
        if (item == "DONE") {
            doneCount++;
            continue;
        }
        std::cout << item << std::endl;
    }
    std::cout << "DONE" << std::endl;
}