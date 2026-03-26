#ifndef SHAPEVIEW_H
#define SHAPEVIEW_H

#include "ShapeViewModel.h"
#include <iostream>
#include <string>

class ShapeView {
private:
    ShapeViewModel& viewModel;
    bool running = true;

public:
    ShapeView(ShapeViewModel& vm) : viewModel(vm) {}
    void run();

private:
    // UI Only Functions
    void clearScreen();
    void drawHeader();
    void drawShapes();
    void drawMenu();
    void handleMenuChoice();
    void pause();

    // Input Helpers
    int readInt(const std::string& prompt);
    double readDouble(const std::string& prompt);
    std::string readString(const std::string& prompt);
    
    // View-specific command handlers (that call ViewModel logic)
    void addShapeUI(const std::string& type);
    void showStatistics();
};

#endif