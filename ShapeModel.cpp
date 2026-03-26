#include "ShapeModel.h"
#include <sstream>
#include <vector>
#include <string>

void ShapeModel::saveToFile(const std::string& filename) {
    std::ofstream out(filename);

    if (!out) {
        lastMessage = "Failed to open file for saving";
        return;
    }

    out << nextId << "\n";
    out << shapes.size() << "\n";

    for (const auto& s : shapes) {
        out << s.id << "|" << s.type << "|" << s.x << "|" << s.y << "|"
            << s.width << "|" << s.height << "|" << s.color.r << "|"
            << s.color.g << "|" << s.color.b << "|" << s.selected << "\n";
    }

    lastMessage = "Shapes saved to file";
}

void ShapeModel::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);

    if (!in) {
        lastMessage = "Failed to open file for loading";
        return;
    }

    std::vector<Shape> loadedShapes;
    int loadedNextId = 1;
    size_t count = 0;

    std::string line;
    if (!getline(in, line)) {
        lastMessage = "Invalid file format";
        return;
    }
    loadedNextId = std::stoi(line);

    if (!getline(in, line)) {
        lastMessage = "Invalid file format";
        return;
    }
    count = static_cast<size_t>(std::stoul(line));

    for (size_t i = 0; i < count; ++i) {
        if (!getline(in, line)) {
            lastMessage = "Unexpected end of file";
            return;
        }

        std::stringstream ss(line);
        std::vector<std::string> parts;
        std::string part;

        while (getline(ss, part, '|')) {
            parts.push_back(part);
        }

        if (parts.size() == 10) {
            Shape s;
            s.id = std::stoi(parts[0]);
            s.type = parts[1];
            s.x = std::stod(parts[2]);
            s.y = std::stod(parts[3]);
            s.width = std::stod(parts[4]);
            s.height = std::stod(parts[5]);
            s.color.r = std::stoi(parts[6]);
            s.color.g = std::stoi(parts[7]);
            s.color.b = std::stoi(parts[8]);
            s.selected = (std::stoi(parts[9]) != 0);
            loadedShapes.push_back(s);
        }
    }

    shapes = loadedShapes;
    nextId = loadedNextId;
    lastMessage = "Shapes loaded from file";
}