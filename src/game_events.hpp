/*
This header file describes the interface between an observable object and its
observers: each event carries all the data an observer needs.
*/

#ifndef GAME_EVENTS_HPP
#define GAME_EVENTS_HPP

#include <string>
#include <variant>
#include <vector>

#include "food.hpp"
#include "station.hpp"
#include "types.hpp"

enum class GamePhase { MENU, PLAYING, PAUSED, GAME_OVER };

struct CharacterPosChanged {
  entity_id_t id;
  pos_x_t x;
  pos_y_t y;
};

struct CharacterSpeedChanged {
  entity_id_t id;
  speed_t speed;
};

struct HeldChanged {
  Held held;
};

struct StationChanged {
  Station station;
};

// Station the player would use now, -1 if there is none within reach.
struct TargetChanged {
  entity_id_t station_id;
};

struct OrdersChanged {
  std::vector<Order> orders;
};

struct ScoreChanged {
  score_t score;
  score_t best;
  int served;
  int missed;
};

struct TimeChanged {
  seconds_t remaining;
};

struct PhaseChanged {
  GamePhase phase;
};

struct MessageSent {
  std::string text;
  bool is_good;
};

using GameEvents =
    std::variant<CharacterPosChanged, CharacterSpeedChanged, HeldChanged,
                 StationChanged, TargetChanged, OrdersChanged, ScoreChanged,
                 TimeChanged, PhaseChanged, MessageSent>;

#endif
