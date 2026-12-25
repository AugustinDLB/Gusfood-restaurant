#include "key_binding.hpp"
#include "raylib.h"

KeyBinding::KeyBinding() {
  keyMap[KEY_LEFT] = PlayerAction::MOVE_LEFT;
  keyMap[KEY_RIGHT] = PlayerAction::MOVE_RIGHT;
  keyMap[KEY_UP] = PlayerAction::MOVE_UP;
  keyMap[KEY_DOWN] = PlayerAction::MOVE_DOWN;
  // raylib names keys after their place on a US keyboard:
  // this is WASD on QWERTY and ZQSD on AZERTY.
  keyMap[KEY_A] = PlayerAction::MOVE_LEFT;
  keyMap[KEY_D] = PlayerAction::MOVE_RIGHT;
  keyMap[KEY_W] = PlayerAction::MOVE_UP;
  keyMap[KEY_S] = PlayerAction::MOVE_DOWN;

  keyMap[KEY_SPACE] = PlayerAction::INTERACT;
  keyMap[KEY_E] = PlayerAction::INTERACT;
  keyMap[KEY_ENTER] = PlayerAction::START;
  keyMap[KEY_KP_ENTER] = PlayerAction::START;
  keyMap[KEY_P] = PlayerAction::PAUSE;
}

const PlayerAction *KeyBinding::getAction(int key) const {
  const auto it = keyMap.find(key);
  return it != keyMap.end() ? &it->second : nullptr;
}

void KeyBinding::rebindKey(int key, PlayerAction action) {
  keyMap[key] = action;
}

void KeyBinding::unbindKey(int key) { keyMap.erase(key); }
