#ifndef SHAPEMODEL_H
#define SHAPEMODEL_H

#include "Shape.h"
#include <vector>
#include <string>
#include <fstream>

class ShapeModel {
public:
    std::vector<Shape> shapes;
    std::string lastMessage;
    int nextId = 1;

    // Functions made public and parameterized
    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);
};

#endif