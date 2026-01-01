#ifndef COEDITOR_H
#define COEDITOR_H
#include <thread>
#include <chrono>
#include "Bounded_Buffer.h"
class CoEditor{
private:
    Bounded_Buffer* inBuffer;
    Bounded_Buffer* outBuffer;
public:
    CoEditor (Bounded_Buffer* inBuffer, Bounded_Buffer* outBuffer);
    ~CoEditor();
    void edit();
};
#endif

