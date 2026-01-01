#ifndef SCREENMANAGER_H
#define SCREENMANAGER_H
#include "Bounded_Buffer.h"
#include <iostream>

class ScreenManager {
private:
    Bounded_Buffer* inBuffer;
public:
    ScreenManager(Bounded_Buffer* inBuffer);
    ~ScreenManager();
    void display();
};
#endif