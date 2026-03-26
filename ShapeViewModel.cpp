#include "ShapeViewModel.h"
#include <algorithm>
#include <cctype>
#include <string>
#include <sstream>

void ShapeViewModel::seedData() {
    model.shapes.push_back({model.nextId++, "Rectangle", 10, 10, 40, 20, {255, 0, 0}, true});
    model.shapes.push_back({model.nextId++, "Circle", 30, 15, 25, 25, {0, 255, 0}, false});
    model.shapes.push_back({model.nextId++, "Rectangle", 5, 40, 15, 10, {0, 0, 255}, false});
}

double ShapeViewModel::computeArea(const Shape& s) const {
    if (s.type == "Rectangle") return s.width * s.height;
    if (s.type == "Circle") {
        double radius = s.width / 2.0;
        return 3.141592653589793 * radius * radius;
    }
    return 0.0;
}

int ShapeViewModel::clampColor(int value) {
    if (value < 0) return 0;
    if (value > 255) return 255;
    return value;
}

Shape* ShapeViewModel::getSelectedShape() {
    for (auto& s : model.shapes) {
        if (s.selected) return &s;
    }
    return nullptr;
}

void ShapeViewModel::addShape(const std::string& type, double x, double y, double w, double h, int r, int g, int b) {
    for (auto& s : model.shapes) s.selected = false; //

    Shape s;
    s.id = model.nextId++;
    s.type = type;
    s.x = x;
    s.y = y;
    s.width = w;
    s.height = (type == "Circle") ? w : h; // Circle logic from monolith
    s.color = {clampColor(r), clampColor(g), clampColor(b)};
    s.selected = true;

    model.shapes.push_back(s);
    lastMessage = type + " added and selected";
}

void ShapeViewModel::selectShape(int id) {
    bool found = false;
    for (auto& s : model.shapes) {
        s.selected = false;
        if (s.id == id) {
            s.selected = true;
            found = true;
        }
    }
    lastMessage = found ? "Shape selected" : "Shape ID not found"; //
}

void ShapeViewModel::moveSelectedShape(double dx, double dy) {
    Shape* s = getSelectedShape();
    if (!s) {
        lastMessage = "No selected shape to move";
        return;
    }
    s->x += dx;
    s->y += dy;
    lastMessage = "Moved shape " + std::to_string(s->id); //
}

void ShapeViewModel::resizeSelectedShape(double newW, double newH) {
    Shape* s = getSelectedShape();
    if (!s) {
        lastMessage = "No selected shape to resize";
        return;
    }
    s->width = newW;
    s->height = (s->type == "Circle") ? newW : newH;
    lastMessage = "Selected shape resized"; //
}

void ShapeViewModel::recolorSelectedShape(int r, int g, int b) {
    Shape* s = getSelectedShape();
    if (!s) {
        lastMessage = "No selected shape to recolor";
        return;
    }
    s->color.r = clampColor(r);
    s->color.g = clampColor(g);
    s->color.b = clampColor(b);
    lastMessage = "Selected shape color updated";
}

void ShapeViewModel::deleteSelectedShape() {
    auto it = std::remove_if(model.shapes.begin(), model.shapes.end(), [](const Shape& s) {
        return s.selected;
    });

    if (it == model.shapes.end()) {
        lastMessage = "No selected shape to delete";
        return;
    }

    model.shapes.erase(it, model.shapes.end());
    if (!model.shapes.empty()) model.shapes.front().selected = true;
    lastMessage = "Selected shape deleted"; //
}

void ShapeViewModel::sortShapesByArea() {
    std::sort(model.shapes.begin(), model.shapes.end(), [this](const Shape& a, const Shape& b) {
        return computeArea(a) < computeArea(b);
    });
    lastMessage = "Shapes sorted by area"; //
}

void ShapeViewModel::clearAllShapes() {
    model.shapes.clear();
    lastMessage = "All shapes cleared"; //
}

void ShapeViewModel::searchByType(const std::string& query) {
    std::string lowerQuery = query;
    // Convert search query to lowercase
    std::transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), 
                   [](unsigned char c){ return std::tolower(c); });

    std::stringstream ss;
    int matches = 0;
    const auto& shapes = model.shapes;

    for (const auto& s : shapes) {
        std::string typeLower = s.type;
        // Convert shape type to lowercase for comparison
        std::transform(typeLower.begin(), typeLower.end(), typeLower.begin(), 
                       [](unsigned char c){ return std::tolower(c); });

        if (typeLower.find(lowerQuery) != std::string::npos) {
            ss << "ID " << s.id << ": " << s.type 
               << " at (" << s.x << ", " << s.y << ")\n";
            matches++;
        }
    }

    if (matches == 0) {
        lastMessage = "No shapes matched '" + query + "'";
    } else {
        lastMessage = "Found " + std::to_string(matches) + " matches:\n" + ss.str();
    }
}