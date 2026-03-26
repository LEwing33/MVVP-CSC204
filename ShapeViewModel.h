#ifndef SHAPEVIEWMODEL_H
#define SHAPEVIEWMODEL_H

#include "ShapeModel.h"
#include <string>

class ShapeViewModel {
private:
    ShapeModel& model;
    std::string lastMessage = "Welcome to Shape Manager";

public:
    ShapeViewModel(ShapeModel& m) : model(m) {}

    // Logic & Math Functions
    double computeArea(const Shape& s) const;
    int clampColor(int value);
    void seedData();
    
    // Getters for the View
    const std::vector<Shape>& getShapes() const { return model.shapes; }
    std::string getLastMessage() const { return lastMessage; }
    void setLastMessage(std::string msg) { lastMessage = msg; }
    
    // Pointer helpers
    Shape* getSelectedShape();


    // Logic functions moved from main.cpp
    void addShape(const std::string& type, double x, double y, double w, double h, int r, int g, int b);
    void selectShape(int id);
    void moveSelectedShape(double dx, double dy);
    void resizeSelectedShape(double newW, double newH);
    void recolorSelectedShape(int r, int g, int b);
    void deleteSelectedShape();
    void sortShapesByArea();
    void clearAllShapes();
    void searchByType(const std::string& query);

    // Add to ShapeViewModel.h
    void saveToFile(const std::string& filename) { 
        model.saveToFile(filename); 
        lastMessage = model.lastMessage; 
    }

    void loadFromFile(const std::string& filename) { 
        model.loadFromFile(filename); 
        lastMessage = model.lastMessage; 
    };
};
#endif