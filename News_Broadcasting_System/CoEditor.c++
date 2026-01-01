#include "CoEditor.h"

CoEditor::CoEditor(Bounded_Buffer* inBuffer, Bounded_Buffer* outBuffer)
    : inBuffer(inBuffer), outBuffer(outBuffer) {}

CoEditor::~CoEditor() {}

void CoEditor::edit() {
    while (true) {
        std::string item = inBuffer->remove();
        if (item == "DONE") {
            outBuffer->insert(item);
            break;  
        }     
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        outBuffer->insert(item);
    }
}