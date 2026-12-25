#ifndef KEY_BINDING_HPP
#define KEY_BINDING_HPP

#include <map>

#include "player_action.hpp"

// Configurable mapping between keys and actions
class KeyBinding {
private:
  std::map<int, PlayerAction> keyMap;

public:
  KeyBinding();

  // Action bound to a key, nullptr if there is none
  const PlayerAction *getAction(int key) const;
  void rebindKey(int key, PlayerAction action);
  void unbindKey(int key);
};

#endif
