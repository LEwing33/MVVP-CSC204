#include "ShapeView.h"
#include <limits>
#include <iomanip>
#include <sstream>

void ShapeView::run() {
    viewModel.seedData();
    while (running) {
        clearScreen();
        drawHeader();
        drawShapes();
        drawMenu();
        handleMenuChoice();
    }
}

void ShapeView::drawMenu() {
        std::cout << "Menu:\n";
        std::cout << " 1. Add Rectangle\n";
        std::cout << " 2. Add Circle\n";
        std::cout << " 3. Select Shape By ID\n";
        std::cout << " 4. Move Selected Shape\n";
        std::cout << " 5. Resize Selected Shape\n";
        std::cout << " 6. Change Selected Shape Color\n";
        std::cout << " 7. Delete Selected Shape\n";
        std::cout << " 8. Show Shape Statistics\n";
        std::cout << " 9. Save Shapes To File\n";
        std::cout << "10. Load Shapes From File\n";
        std::cout << "11. Sort Shapes By Area\n";
        std::cout << "12. Search Shapes By Type\n";
        std::cout << "13. Clear All Shapes\n";
        std::cout << "14. Exit\n\n";
    }

void ShapeView::drawHeader() {
    std::cout << "==============================================\n";
    std::cout << "            SHAPE MANAGER (MVVM)             \n";
    std::cout << "==============================================\n";
    std::cout << "Last message: " << viewModel.getLastMessage() << "\n\n";
}

void ShapeView::drawShapes() {
        const auto& shapes = viewModel.getShapes();
        if (shapes.empty()) {
            std::cout << "No shapes in the scene.\n\n";
            return;
        }

        std::cout << std::left
                  << std::setw(5) << "ID"
                  << std::setw(12) << "Type"
                  << std::setw(10) << "X"
                  << std::setw(10) << "Y"
                  << std::setw(10) << "Width"
                  << std::setw(10) << "Height"
             << std::setw(18) << "Color"
             << std::setw(10) << "Selected"
             << "\n";

        std::cout << std::string(85, '-') << "\n";

        for (const auto& s : shapes) {
            std::ostringstream colorText;
            colorText << "(" << s.color.r << "," << s.color.g << "," << s.color.b << ")";

            std::cout << std::left
                 << std::setw(5) << s.id
                 << std::setw(12) << s.type
                 << std::setw(10) << s.x
                 << std::setw(10) << s.y
                 << std::setw(10) << s.width
                 << std::setw(10) << s.height
                 << std::setw(18) << colorText.str()
                 << std::setw(10) << (s.selected ? "Yes" : "No")
                 << "\n";
        }

        std::cout << "\n";
    }

void ShapeView::handleMenuChoice() {
    int choice = readInt("Enter choice: ");
    switch (choice) {
        case 1:  addShapeUI("Rectangle"); break;
        case 2:  addShapeUI("Circle"); break;
        case 3:  viewModel.selectShape(readInt("Enter shape ID to select: ")); pause(); break;
        case 4: {
            double dx = readDouble("Enter delta x: ");
            double dy = readDouble("Enter delta y: ");
            
            viewModel.moveSelectedShape(dx, dy); 
            pause(); 
            break;
        }
        case 5: {
            double newW = readDouble("Enter new width: ");
            double newH = readDouble("Enter new height: ");
            
            viewModel.resizeSelectedShape(newW, newH); 
            pause(); 
            break;
            }
        case 6: {
            int r = readInt("R: ");
            int g = readInt("G: ");
            int b = readInt("B: ");
            
            viewModel.recolorSelectedShape(r, g, b); 
            pause(); 
            break;
        }
        case 7:  viewModel.deleteSelectedShape(); pause(); break;
        case 8:  showStatistics(); break;
        case 9: {
            std::string filename = readString("Enter filename to save (e.g., shapes.txt): ");
            viewModel.saveToFile(filename); 
            pause();
            break;
        }
        case 10: {
            std::string filename = readString("Enter filename to load (e.g., shapes.txt): ");
            viewModel.loadFromFile(filename);
            pause();
            break;
        }
        case 11: viewModel.sortShapesByArea(); pause(); break;
        case 12: {
            std::string query = readString("Enter type to search for: ");
            viewModel.searchByType(query);
            pause(); 
            break;
        }
        case 13: if(readString("Type YES to clear: ") == "YES") viewModel.clearAllShapes(); pause(); break;
        case 14: running = false; break;
        default: viewModel.setLastMessage("Invalid choice"); break;
    }
}

void ShapeView::addShapeUI(const std::string& type) {
    double x = readDouble("Enter x: ");
    double y = readDouble("Enter y: ");
    double w = readDouble("Enter width: ");
    double h = (type == "Circle") ? w : readDouble("Enter height: ");
    int r = readInt("R: ");
    int g = readInt("G: ");
    int b = readInt("B: ");
    
    viewModel.addShape(type, x, y, w, h, r, g, b);
    pause();
}

int ShapeView::readInt(const std::string& prompt) {
    int val;
    std::cout << prompt;
    while (!(std::cin >> val)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. " << prompt;
    }
    std::cin.ignore();
    return val;
}

void ShapeView::clearScreen() {
    for (int i = 0; i < 30; ++i) std::cout << '\n';
}

double ShapeView::readDouble(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        std::stringstream ss(line);
        double value;
        char extra;
        if (ss >> value && !(ss >> extra)) return value;
        std::cout << "Invalid numeric input. Try again.\n";
    }
}

std::string ShapeView::readString(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

void ShapeView::showStatistics() {
    clearScreen();
    drawHeader();

    int rectangles = 0;
    int circles = 0;
    double totalArea = 0.0;
    const auto& shapes = viewModel.getShapes();

    for (const auto& s : shapes) {
        if (s.type == "Rectangle") rectangles++;
        else if (s.type == "Circle") circles++;
        totalArea += viewModel.computeArea(s);
    }

    std::cout << "Scene Statistics\n----------------\n";
    std::cout << "Total shapes: " << shapes.size() << "\n";
    std::cout << "Rectangles : " << rectangles << "\n";
    std::cout << "Circles    : " << circles << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Total area : " << totalArea << "\n";

    Shape* selected = viewModel.getSelectedShape();
    if (selected) {
        std::cout << "Selected ID: " << selected->id << "\n";
        std::cout << "Selected area: " << viewModel.computeArea(*selected) << "\n";
    } else {
        std::cout << "Selected ID: none\n";
    }

    pause();
    viewModel.setLastMessage("Displayed statistics");
}

void ShapeView::pause() {
    std::cout << "\nPress Enter to continue...";
    std::string dummy;
    std::getline(std::cin, dummy);
}