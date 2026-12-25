// Tests of the game rules. No window and no raylib needed.
#include <cstdlib>
#include <iostream>

#include "game_rules.hpp"
#include "gusfood_model.hpp"
#include "observer.hpp"

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      std::cerr << __FILE__ << ":" << __LINE__ << ": " #condition "\n";        \
      std::exit(1);                                                            \
    }                                                                          \
  } while (false)

constexpr seconds_t FRAME = 1.0f / 60;

static void wait(GusFoodModel &m, const seconds_t duration) {
  for (int i = 0; i < duration / FRAME; i++)
    m.update(FRAME);
}

static void walk_x(GusFoodModel &m, const pos_x_t x) {
  for (int i = 0; i < 1000 && m.get_player_pos_x() != x; i++) {
    m.get_player_pos_x() < x ? m.move_player_right() : m.move_player_left();
    m.update(FRAME);
  }
  CHECK(m.get_player_pos_x() == x);
}

static void walk_y(GusFoodModel &m, const pos_y_t y) {
  for (int i = 0; i < 1000 && m.get_player_pos_y() != y; i++) {
    m.get_player_pos_y() < y ? m.move_player_down() : m.move_player_up();
    m.update(FRAME);
  }
  CHECK(m.get_player_pos_y() == y);
}

// Goes through the free corridors above and below the island, then interacts.
static void use(GusFoodModel &m, const StationType type,
                const Ingredient ingredient = Ingredient::BREAD) {
  for (const Station &s : m.get_stations()) {
    if (s.type != type ||
        (type == StationType::CRATE && s.ingredient != ingredient))
      continue;
    const pos_y_t y = s.entity.get_pos_y();
    const pos_y_t stop = y < MAP_Y_SIZE / 2 ? y + 4 : y - 4;
    if ((m.get_player_pos_y() < 20) != (stop < 20)) {
      walk_x(m, 28); // left of the island
    }
    walk_y(m, stop);
    walk_x(m, s.entity.get_pos_x());
    m.update(FRAME);
    m.interact();
    return;
  }
  CHECK(false);
}

static bool empty_hands(const GusFoodModel &m) {
  return std::holds_alternative<std::monostate>(m.get_held());
}

static void put_on_plate(GusFoodModel &m, const Ingredient i) {
  use(m, StationType::CRATE, i);
  if (i != Ingredient::BREAD) {
    const bool is_steak = i == Ingredient::STEAK;
    const StationType work =
        is_steak ? StationType::STOVE : StationType::CUTTING_BOARD;
    use(m, work);
    CHECK(empty_hands(m));
    wait(m, (is_steak ? rules::COOK_TIME : rules::CHOP_TIME) + 0.1f);
    m.interact();
    CHECK(std::get<Item>(m.get_held()).preparation == Preparation::READY);
  }
  use(m, StationType::PLATE);
  CHECK(empty_hands(m));
}

struct Recorder : IObserver {
  int positions = 0, phases = 0;
  using IObserver::IObserver;
  void update(const GameEvents &event) override {
    positions += std::holds_alternative<CharacterPosChanged>(event);
    phases += std::holds_alternative<PhaseChanged>(event);
  }
};

static void test_phases() {
  GusFoodModel m(1);
  m.move_player_left();
  m.update(FRAME);
  CHECK(m.get_player_pos_x() == rules::PLAYER_INIT_X); // still in the menu
  m.start_game();
  CHECK(m.get_phase() == GamePhase::PLAYING);
  m.toggle_pause();
  wait(m, 5);
  CHECK(m.get_time_left() == rules::GAME_DURATION);
  m.toggle_pause();
  wait(m, rules::GAME_DURATION + 1);
  CHECK(m.get_phase() == GamePhase::GAME_OVER);
  CHECK(m.get_score() == 0); // never negative
  m.start_game();
  CHECK(m.get_phase() == GamePhase::PLAYING);
  CHECK(m.get_time_left() == rules::GAME_DURATION);
}

static void test_collisions() {
  GusFoodModel m(1);
  m.start_game();
  for (int i = 0; i < 300; i++) {
    m.move_player_up();
    m.update(FRAME);
  }
  CHECK(m.get_player_pos_y() == 24); // stopped by the island
  for (int i = 0; i < 300; i++) {
    m.move_player_left();
    m.move_player_down();
    m.update(FRAME);
  }
  CHECK(m.get_player_pos_x() == 12); // slides, then stopped by the trash
  CHECK(m.get_player_pos_y() == 37);
}

static void test_speed() {
  GusFoodModel m(1);
  m.start_game();
  for (int i = 0; i < 60; i++) {
    m.move_player_right();
    m.update(FRAME);
  }
  const int cells = m.get_player_pos_x() - rules::PLAYER_INIT_X;
  CHECK(std::abs(cells - rules::PLAYER_SPEED) <= 1);
}

static void test_observer() {
  GusFoodModel m(1);
  {
    Recorder r(m);
    m.start_game();
    CHECK(r.phases == 1 && r.positions == 1);
    m.move_player_right();
    m.update(FRAME);
    CHECK(r.positions == 2);
  }
  m.update(FRAME); // the recorder is detached: must not crash
}

static void test_burnt_steak() {
  GusFoodModel m(1);
  m.start_game();
  use(m, StationType::CRATE, Ingredient::STEAK);
  use(m, StationType::PLATE);
  CHECK(!empty_hands(m)); // raw: refused
  use(m, StationType::STOVE);
  wait(m, rules::BURN_TIME + 0.1f);
  m.interact();
  CHECK(std::get<Item>(m.get_held()).preparation == Preparation::BURNT);
  use(m, StationType::PLATE);
  CHECK(!empty_hands(m)); // burnt: refused
  use(m, StationType::TRASH);
  CHECK(empty_hands(m));
}

static void test_chopping_needs_the_player() {
  GusFoodModel m(1);
  m.start_game();
  use(m, StationType::CRATE, Ingredient::TOMATO);
  use(m, StationType::CUTTING_BOARD);
  walk_x(m, 20);
  wait(m, 5);
  for (const Station &s : m.get_stations()) {
    if (s.item)
      CHECK(s.item->preparation == Preparation::RAW);
  }
}

static void test_wrong_delivery() {
  GusFoodModel m(1);
  m.start_game();
  put_on_plate(m, Ingredient::BREAD); // bread alone is not a recipe
  m.interact();
  use(m, StationType::DELIVERY);
  CHECK(!empty_hands(m));
  CHECK(m.get_score() == 0);
}

// Cooks whatever the first customer wants, for many random games.
static void test_every_recipe_can_be_served() {
  std::set<std::string> cooked;
  for (unsigned int seed = 0; seed < 40; seed++) {
    GusFoodModel m(seed);
    m.start_game();
    m.update(FRAME);
    CHECK(m.get_orders().size() == 1);
    const Order order = m.get_orders().front();
    for (const Ingredient i : order.recipe.ingredients)
      put_on_plate(m, i);
    m.interact();
    CHECK(std::get<Dish>(m.get_held()) == order.recipe.ingredients);
    use(m, StationType::DELIVERY);
    CHECK(empty_hands(m)); // served before the customer left
    CHECK(m.get_score() >= order.recipe.points);
    const score_t score = m.get_score();
    CHECK(m.get_orders().empty() || m.get_orders().front().id != order.id);
    cooked.insert(order.recipe.name);
    CHECK(score <= order.recipe.points + rules::MAX_SPEED_BONUS);
  }
  CHECK(cooked.size() == all_recipes().size());
}

int main() {
  test_phases();
  test_collisions();
  test_speed();
  test_observer();
  test_burnt_steak();
  test_chopping_needs_the_player();
  test_wrong_delivery();
  test_every_recipe_can_be_served();
  std::cout << "All tests passed\n";
  return 0;
}
