#ifndef GAME_RULES_HPP
#define GAME_RULES_HPP

#include <cstddef>

#include "types.hpp"

// Every value to tweak in order to balance the game.
namespace rules {
constexpr seconds_t GAME_DURATION = 180;

constexpr speed_t PLAYER_SPEED = 22;
constexpr obj_size_t PLAYER_SIZE = 2;
constexpr pos_x_t PLAYER_INIT_X = 40;
constexpr pos_y_t PLAYER_INIT_Y = 28;

constexpr obj_size_t STATION_SIZE = 2;
constexpr int REACH = 1; // max gap, in cells, between player and station

constexpr seconds_t CHOP_TIME = 2; // the player has to stay near the board
constexpr seconds_t COOK_TIME = 5;
constexpr seconds_t BURN_TIME = 12; // counted from the start of the cooking

constexpr std::size_t MAX_ORDERS = 4;
// Both go from START to END while the game goes on.
constexpr seconds_t ORDER_INTERVAL_START = 16;
constexpr seconds_t ORDER_INTERVAL_END = 9;
constexpr seconds_t PATIENCE_START = 55;
constexpr seconds_t PATIENCE_END = 38;

constexpr score_t MAX_SPEED_BONUS = 50; // for an instant delivery
constexpr score_t MISSED_ORDER_PENALTY = 20;
} // namespace rules

#endif
