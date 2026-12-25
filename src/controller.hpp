#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include "key_binding.hpp"
#include "player_action.hpp"
#include "view_listener.hpp"

class GusFoodModel;

// Turns what happens in the view into actions on the model.
class Controller : public ViewListener {
private:
  GusFoodModel &model;
  KeyBinding keyBinding;

public:
  explicit Controller(GusFoodModel &model);

  void key_pressed(const int &key) override;
  void key_held(const int &key) override;
  void frame_elapsed(const float &dt) override;
  void rebindKey(const int key, const PlayerAction action);
};

#endif
