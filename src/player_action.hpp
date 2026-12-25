#ifndef PLAYER_ACTION_HPP
#define PLAYER_ACTION_HPP

// Logical actions, independent from the physical keys
enum class PlayerAction {
  MOVE_LEFT,
  MOVE_RIGHT,
  MOVE_UP,
  MOVE_DOWN,
  INTERACT,
  START,
  PAUSE
};

#endif
