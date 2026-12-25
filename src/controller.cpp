#include "controller.hpp"
#include "gusfood_model.hpp"

Controller::Controller(GusFoodModel &model) : model(model) {}

// The model knows nothing about keys, only about actions.
void Controller::key_pressed(const int &key) {
  const PlayerAction *action = keyBinding.getAction(key);
  if (action == nullptr)
    return;

  switch (*action) {
  case PlayerAction::INTERACT:
    model.interact();
    break;
  case PlayerAction::START:
    model.start_game();
    break;
  case PlayerAction::PAUSE:
    model.toggle_pause();
    break;
  default: // moves are handled in key_held
    break;
  }
}

void Controller::key_held(const int &key) {
  const PlayerAction *action = keyBinding.getAction(key);
  if (action == nullptr)
    return;

  switch (*action) {
  case PlayerAction::MOVE_LEFT:
    model.move_player_left();
    break;
  case PlayerAction::MOVE_RIGHT:
    model.move_player_right();
    break;
  case PlayerAction::MOVE_UP:
    model.move_player_up();
    break;
  case PlayerAction::MOVE_DOWN:
    model.move_player_down();
    break;
  default:
    break;
  }
}

void Controller::frame_elapsed(const float &dt) { model.update(dt); }

void Controller::rebindKey(const int key, const PlayerAction action) {
  keyBinding.rebindKey(key, action);
}
