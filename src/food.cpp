#include "food.hpp"

const std::vector<Recipe> &all_recipes() {
  static const std::vector<Recipe> recipes = {
      {"Salad", {Ingredient::LETTUCE, Ingredient::TOMATO}, 40},
      {"Veggie sandwich",
       {Ingredient::BREAD, Ingredient::LETTUCE, Ingredient::TOMATO},
       50},
      {"Steak sandwich", {Ingredient::BREAD, Ingredient::STEAK}, 50},
      {"Burger",
       {Ingredient::BREAD, Ingredient::STEAK, Ingredient::LETTUCE},
       70},
      {"Gus special",
       {Ingredient::BREAD, Ingredient::STEAK, Ingredient::LETTUCE,
        Ingredient::TOMATO},
       100},
  };
  return recipes;
}

// Bread is the only ingredient that can be served as it is.
Item fresh_item(const Ingredient ingredient) {
  return {ingredient, ingredient == Ingredient::BREAD ? Preparation::READY
                                                      : Preparation::RAW};
}

std::string ingredient_name(const Ingredient ingredient) {
  switch (ingredient) {
  case Ingredient::BREAD:
    return "Bread";
  case Ingredient::STEAK:
    return "Steak";
  case Ingredient::LETTUCE:
    return "Lettuce";
  case Ingredient::TOMATO:
    return "Tomato";
  }
  return "";
}
