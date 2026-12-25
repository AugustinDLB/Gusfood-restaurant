#include <algorithm>
#include <cstdlib>

#include "game_rules.hpp"
#include "gusfood_model.hpp"

GusFoodModel::GusFoodModel(const unsigned int seed)
    : player(rules::PLAYER_INIT_X, rules::PLAYER_INIT_Y, rules::PLAYER_SIZE,
             rules::PLAYER_SPEED),
      time_left(rules::GAME_DURATION), random(seed) {
  // Top wall: ingredients, then preparation
  add_station(StationType::CRATE, 8, 3, Ingredient::BREAD);
  add_station(StationType::CRATE, 16, 3, Ingredient::STEAK);
  add_station(StationType::CRATE, 24, 3, Ingredient::LETTUCE);
  add_station(StationType::CRATE, 32, 3, Ingredient::TOMATO);
  add_station(StationType::CUTTING_BOARD, 46, 3);
  add_station(StationType::CUTTING_BOARD, 54, 3);
  add_station(StationType::STOVE, 64, 3);
  add_station(StationType::STOVE, 72, 3);
  // Island in the middle
  add_station(StationType::PLATE, 36, 20);
  add_station(StationType::PLATE, 40, 20);
  add_station(StationType::PLATE, 44, 20);
  // Bottom wall
  add_station(StationType::TRASH, 8, 37);
  add_station(StationType::DELIVERY, 40, 37);

  map.set_area(player.get_pos_x(), player.get_pos_y(), player.get_obj_size(),
               MapState::PLAYER);
}

void GusFoodModel::add_station(const StationType type, const pos_x_t x,
                               const pos_y_t y, const Ingredient ingredient) {
  Station station;
  station.type = type;
  station.entity = Entity(x, y, rules::STATION_SIZE, 0);
  station.ingredient = ingredient;
  stations.push_back(station);
  map.set_area(x, y, rules::STATION_SIZE, MapState::STATION);
}

// ---------------------------------------------------------------- game flow

void GusFoodModel::start_game() {
  if (phase == GamePhase::PLAYING || phase == GamePhase::PAUSED)
    return;

  map.set_area(player.get_pos_x(), player.get_pos_y(), player.get_obj_size(),
               MapState::FREE);
  player.set_pos_x(rules::PLAYER_INIT_X);
  player.set_pos_y(rules::PLAYER_INIT_Y);
  map.set_area(player.get_pos_x(), player.get_pos_y(), player.get_obj_size(),
               MapState::PLAYER);

  for (Station &station : stations) {
    station.item.reset();
    station.elapsed = 0;
    station.dish.clear();
  }
  orders.clear();
  held = std::monostate{};
  score = served = missed = 0;
  time_left = rules::GAME_DURATION;
  next_order_in = 0; // the first customer is already there
  target_id = -1;
  wanted_x = wanted_y = 0;
  pending_cells = 1;
  phase = GamePhase::PLAYING;
  publish_all();
}

void GusFoodModel::toggle_pause() {
  if (phase == GamePhase::PLAYING)
    set_phase(GamePhase::PAUSED);
  else if (phase == GamePhase::PAUSED)
    set_phase(GamePhase::PLAYING);
}

void GusFoodModel::update(const seconds_t dt) {
  if (phase == GamePhase::PLAYING) {
    update_player(dt);
    update_target();
    update_stations(dt);
    update_orders(dt);

    time_left = std::max(0.0f, time_left - dt);
    notify(TimeChanged{time_left});
    if (time_left <= 0) {
      best_score = std::max(best_score, score);
      notify_score();
      set_phase(GamePhase::GAME_OVER);
    }
  }
  wanted_x = wanted_y = 0;
}

// ------------------------------------------------------------------- player

void GusFoodModel::move_player_up() { wanted_y = -1; }
void GusFoodModel::move_player_down() { wanted_y = 1; }
void GusFoodModel::move_player_right() { wanted_x = 1; }
void GusFoodModel::move_player_left() { wanted_x = -1; }

void GusFoodModel::update_player(const seconds_t dt) {
  if (wanted_x == 0 && wanted_y == 0) {
    pending_cells = 1; // the next step will be immediate
    return;
  }
  // Same speed on diagonals: a diagonal step is sqrt(2) times longer
  const float step_cost = (wanted_x != 0 && wanted_y != 0) ? 1.414f : 1.0f;
  pending_cells += player.get_speed() * dt;
  while (pending_cells >= step_cost) {
    pending_cells -= step_cost;
    // One axis at a time, so that the player slides along the walls
    if (wanted_x != 0)
      move_player(wanted_x, 0);
    if (wanted_y != 0)
      move_player(0, wanted_y);
  }
}

bool GusFoodModel::move_player(const mov_x_t mov_x, const mov_y_t mov_y) {
  const pos_x_t pos_x = player.get_pos_x();
  const pos_y_t pos_y = player.get_pos_y();
  const obj_size_t obj_size = player.get_obj_size();

  // The player must not collide with its own area
  map.set_area(pos_x, pos_y, obj_size, MapState::FREE);
  const bool is_clear =
      map.is_area_clear(pos_x + mov_x, pos_y + mov_y, obj_size);
  if (is_clear) {
    player.set_pos_x(pos_x + mov_x);
    player.set_pos_y(pos_y + mov_y);
  }
  map.set_area(player.get_pos_x(), player.get_pos_y(), obj_size,
               MapState::PLAYER);
  if (is_clear)
    notify(CharacterPosChanged{player.get_id(), player.get_pos_x(),
                               player.get_pos_y()});
  return is_clear;
}

// The target is the closest station within reach.
void GusFoodModel::update_target() {
  entity_id_t closest = -1;
  int closest_distance = 0;
  for (const Station &station : stations) {
    const int dx = std::abs(station.entity.get_pos_x() - player.get_pos_x());
    const int dy = std::abs(station.entity.get_pos_y() - player.get_pos_y());
    const int gap = std::max(dx, dy) - station.entity.get_obj_size() -
                    player.get_obj_size();
    const int distance = dx * dx + dy * dy;
    if (gap <= rules::REACH && (closest == -1 || distance < closest_distance)) {
      closest = station.entity.get_id();
      closest_distance = distance;
    }
  }
  if (closest != target_id) {
    target_id = closest;
    notify(TargetChanged{target_id});
  }
}

Station *GusFoodModel::target() {
  for (Station &station : stations) {
    if (station.entity.get_id() == target_id)
      return &station;
  }
  return nullptr;
}

// ------------------------------------------------------------- interactions

void GusFoodModel::interact() {
  if (phase != GamePhase::PLAYING)
    return;
  update_target();
  Station *station = target();
  if (station == nullptr)
    return;

  switch (station->type) {
  case StationType::CRATE:
    use_crate(*station);
    break;
  case StationType::CUTTING_BOARD:
  case StationType::STOVE:
    use_workstation(*station);
    break;
  case StationType::PLATE:
    use_plate(*station);
    break;
  case StationType::TRASH:
    use_trash();
    break;
  case StationType::DELIVERY:
    deliver();
    break;
  }
}

void GusFoodModel::use_crate(Station &station) {
  if (!std::holds_alternative<std::monostate>(held)) {
    say("Your hands are full");
    return;
  }
  set_held(fresh_item(station.ingredient));
}

void GusFoodModel::use_workstation(Station &station) {
  const bool is_stove = station.type == StationType::STOVE;

  if (std::holds_alternative<std::monostate>(held)) {
    if (!station.item) {
      say(is_stove ? "Bring a raw steak here"
                   : "Bring lettuce or a tomato here");
      return;
    }
    const Item item = *station.item;
    station.item.reset();
    station.elapsed = 0;
    notify(StationChanged{station});
    set_held(item);
    return;
  }

  const Item *item = std::get_if<Item>(&held);
  const bool is_accepted = item != nullptr &&
                           item->preparation == Preparation::RAW &&
                           (item->ingredient == Ingredient::STEAK) == is_stove;
  if (!is_accepted) {
    say(is_stove ? "Only raw steaks go on the stove"
                 : "Only whole vegetables go on the board");
    return;
  }
  if (station.item) {
    say("This place is taken");
    return;
  }
  station.item = *item;
  station.elapsed = 0;
  notify(StationChanged{station});
  set_held(std::monostate{});
}

void GusFoodModel::use_plate(Station &station) {
  if (std::holds_alternative<std::monostate>(held)) {
    if (station.dish.empty()) {
      say("Put prepared ingredients on this plate");
      return;
    }
    const Dish dish = station.dish;
    station.dish.clear();
    notify(StationChanged{station});
    set_held(dish);
    return;
  }

  if (const Dish *dish = std::get_if<Dish>(&held)) {
    if (!station.dish.empty()) {
      say("This place is taken");
      return;
    }
    station.dish = *dish;
  } else {
    const Item &item = std::get<Item>(held);
    if (item.preparation == Preparation::BURNT) {
      say("It is burnt, throw it away");
      return;
    }
    if (item.preparation == Preparation::RAW) {
      say(item.ingredient == Ingredient::STEAK ? "Cook it first"
                                               : "Chop it first");
      return;
    }
    if (!station.dish.insert(item.ingredient).second) {
      say(ingredient_name(item.ingredient) + " is already on the plate");
      return;
    }
  }
  notify(StationChanged{station});
  set_held(std::monostate{});
}

void GusFoodModel::use_trash() {
  if (!std::holds_alternative<std::monostate>(held))
    set_held(std::monostate{});
}

void GusFoodModel::deliver() {
  const Dish *dish = std::get_if<Dish>(&held);
  if (dish == nullptr) {
    say("Bring a plate here");
    return;
  }
  // Serve the customer who will leave first
  auto best = orders.end();
  for (auto it = orders.begin(); it != orders.end(); ++it) {
    if (it->recipe.ingredients == *dish &&
        (best == orders.end() || it->remaining < best->remaining))
      best = it;
  }
  if (best == orders.end()) {
    say("Nobody ordered this");
    return;
  }

  const score_t bonus = static_cast<score_t>(
      rules::MAX_SPEED_BONUS * best->remaining / best->patience);
  const score_t points = best->recipe.points + bonus;
  const std::string name = best->recipe.name;
  orders.erase(best);
  score += points;
  served++;
  notify(OrdersChanged{orders});
  notify_score();
  set_held(std::monostate{});
  say(name + " served! +" + std::to_string(points), true);
}

// ----------------------------------------------------------- time going by

void GusFoodModel::update_stations(const seconds_t dt) {
  for (Station &station : stations) {
    if (!station.item || station.item->preparation == Preparation::BURNT)
      continue;

    if (station.type == StationType::CUTTING_BOARD) {
      if (station.item->preparation == Preparation::READY ||
          station.entity.get_id() != target_id)
        continue;
      station.elapsed += dt;
      if (station.elapsed >= rules::CHOP_TIME)
        station.item->preparation = Preparation::READY;
    } else { // STOVE
      station.elapsed += dt;
      if (station.elapsed >= rules::BURN_TIME) {
        station.item->preparation = Preparation::BURNT;
        say("A steak is burnt!");
      } else if (station.elapsed >= rules::COOK_TIME) {
        station.item->preparation = Preparation::READY;
      }
    }
    notify(StationChanged{station});
  }
}

void GusFoodModel::update_orders(const seconds_t dt) {
  for (Order &order : orders)
    order.remaining -= dt;

  const auto first_expired =
      std::stable_partition(orders.begin(), orders.end(),
                            [](const Order &o) { return o.remaining > 0; });
  const int expired = static_cast<int>(orders.end() - first_expired);
  if (expired > 0) {
    orders.erase(first_expired, orders.end());
    missed += expired;
    score = std::max(0, score - expired * rules::MISSED_ORDER_PENALTY);
    notify_score();
    say("A customer left without eating");
  }

  next_order_in -= dt;
  // No need to wait when there is nothing left to do
  if (orders.size() < rules::MAX_ORDERS &&
      (next_order_in <= 0 || orders.empty()))
    add_order();

  notify(OrdersChanged{orders});
}

void GusFoodModel::add_order() {
  const float progress = 1 - time_left / rules::GAME_DURATION;
  const auto evolve = [progress](const seconds_t start, const seconds_t end) {
    return start + (end - start) * progress;
  };
  std::uniform_int_distribution<std::size_t> pick(0, all_recipes().size() - 1);

  const seconds_t patience =
      evolve(rules::PATIENCE_START, rules::PATIENCE_END);
  orders.push_back(
      {next_order_id++, all_recipes()[pick(random)], patience, patience});
  next_order_in =
      evolve(rules::ORDER_INTERVAL_START, rules::ORDER_INTERVAL_END);
}

// ------------------------------------------------------------ notifications

void GusFoodModel::set_phase(const GamePhase new_phase) {
  phase = new_phase;
  notify(PhaseChanged{phase});
}

void GusFoodModel::set_held(const Held &new_held) {
  held = new_held;
  notify(HeldChanged{held});
}

void GusFoodModel::notify_score() {
  notify(ScoreChanged{score, best_score, served, missed});
}

void GusFoodModel::say(const std::string &text, const bool is_good) {
  notify(MessageSent{text, is_good});
}

void GusFoodModel::publish_all() {
  notify(CharacterSpeedChanged{player.get_id(), player.get_speed()});
  notify(CharacterPosChanged{player.get_id(), player.get_pos_x(),
                             player.get_pos_y()});
  for (const Station &station : stations)
    notify(StationChanged{station});
  notify(HeldChanged{held});
  notify(TargetChanged{target_id});
  notify(OrdersChanged{orders});
  notify_score();
  notify(TimeChanged{time_left});
  notify(PhaseChanged{phase});
}

pos_x_t GusFoodModel::get_player_pos_x() const { return player.get_pos_x(); }
pos_y_t GusFoodModel::get_player_pos_y() const { return player.get_pos_y(); }
GamePhase GusFoodModel::get_phase() const { return phase; }
score_t GusFoodModel::get_score() const { return score; }
score_t GusFoodModel::get_best_score() const { return best_score; }
seconds_t GusFoodModel::get_time_left() const { return time_left; }
const Held &GusFoodModel::get_held() const { return held; }
const std::vector<Order> &GusFoodModel::get_orders() const { return orders; }
const std::vector<Station> &GusFoodModel::get_stations() const {
  return stations;
}
