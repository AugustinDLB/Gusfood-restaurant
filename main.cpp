#include "controller.hpp"
#include "gusfood_model.hpp"
#include "view.hpp"

int main() {
  GusFoodModel model;
  View view(model); // attaches itself to the model
  Controller controller(model);
  view.setListener(&controller);
  view.configure();
  model.publish_all(); // the view needs the initial state
  view.run();

  return 0;
}
