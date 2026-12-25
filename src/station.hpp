#ifndef STATION_HPP
#define STATION_HPP

#include <optional>

#include "entity.hpp"
#include "food.hpp"

enum class StationType { CRATE, CUTTING_BOARD, STOVE, PLATE, TRASH, DELIVERY };

struct Station {
  StationType type;
  Entity entity;
  Ingredient ingredient = Ingredient::BREAD; // CRATE: what it provides
  std::optional<Item> item;                  // CUTTING_BOARD and STOVE
  seconds_t elapsed = 0;                     // time spent on `item`
  Dish dish;                                 // PLATE
};

#endif
