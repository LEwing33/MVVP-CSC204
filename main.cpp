#include "ShapeModel.h"
#include "ShapeViewModel.h"
#include "ShapeView.h"

int main() {
    ShapeModel model;
    ShapeViewModel viewModel(model);
    ShapeView view(viewModel);

    view.run();
    return 0;
}