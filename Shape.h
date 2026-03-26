#ifndef SHAPE_H
#define SHAPE_H

#include <string>

struct Color {
    int r = 255;
    int g = 255;
    int b = 255;
};

struct Shape {
    int id = 0;
    std::string type;
    double x = 0.0;
    double y = 0.0;
    double width = 0.0;
    double height = 0.0;
    Color color;
    bool selected = false;
};

#endif