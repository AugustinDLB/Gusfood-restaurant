#ifndef FOOD_HPP
#define FOOD_HPP

#include <set>
#include <string>
#include <variant>
#include <vector>

#include "types.hpp"

enum class Ingredient { BREAD, STEAK, LETTUCE, TOMATO };
enum class Preparation { RAW, READY, BURNT };

struct Item {
  Ingredient ingredient;
  Preparation preparation;
};

// A plate: the set of prepared ingredients put on it.
using Dish = std::set<Ingredient>;

// What the player has in hands: nothing, one ingredient or a plate.
using Held = std::variant<std::monostate, Item, Dish>;

struct Recipe {
  std::string name;
  Dish ingredients;
  score_t points;
};

struct Order {
  int id;
  Recipe recipe;
  seconds_t remaining;
  seconds_t patience; // value of `remaining` when the order arrived
};

const std::vector<Recipe> &all_recipes();
Item fresh_item(const Ingredient ingredient);
std::string ingredient_name(const Ingredient ingredient);

#endif
