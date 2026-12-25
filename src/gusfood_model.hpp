#ifndef GUS_FOOD_MODEL_HPP
#define GUS_FOOD_MODEL_HPP

#include <random>
#include <string>
#include <vector>

#include "entity.hpp"
#include "food.hpp"
#include "game_events.hpp"
#include "map.hpp"
#include "observable.hpp"
#include "station.hpp"
#include "types.hpp"

// All the rules of the game. Knows nothing about keys, pixels or raylib.
class GusFoodModel : public IObservable {
private:
  Map map;
  Entity player;
  std::vector<Station> stations;
  std::vector<Order> orders;
  Held held;
  GamePhase phase = GamePhase::MENU;

  score_t score = 0;
  score_t best_score = 0;
  int served = 0;
  int missed = 0;
  seconds_t time_left = 0;
  seconds_t next_order_in = 0;
  int next_order_id = 0;
  entity_id_t target_id = -1;

  // Direction asked since the last update
  mov_x_t wanted_x = 0;
  mov_y_t wanted_y = 0;
  float pending_cells = 1; // fraction of cells the player can walk now

  std::mt19937 random;

  void add_station(const StationType type, const pos_x_t x, const pos_y_t y,
                   const Ingredient ingredient = Ingredient::BREAD);
  void set_phase(const GamePhase new_phase);
  void notify_score();
  void set_held(const Held &new_held);
  void say(const std::string &text, const bool is_good = false);

  void update_player(const seconds_t dt);
  void update_target();
  void update_stations(const seconds_t dt);
  void update_orders(const seconds_t dt);
  void add_order();
  bool move_player(const mov_x_t mov_x, const mov_y_t mov_y);
  Station *target();

  void use_crate(Station &station);
  void use_workstation(Station &station);
  void use_plate(Station &station);
  void use_trash();
  void deliver();

public:
  explicit GusFoodModel(const unsigned int seed = std::random_device{}());

  void start_game();
  void toggle_pause();
  void update(const seconds_t dt); // makes the time go by

  // The player walks during the next update.
  void move_player_up();
  void move_player_down();
  void move_player_right();
  void move_player_left();
  void interact();
  // Sends the whole state again, for an observer attached lately.
  void publish_all();

  pos_x_t get_player_pos_x() const;
  pos_y_t get_player_pos_y() const;
  GamePhase get_phase() const;
  score_t get_score() const;
  score_t get_best_score() const;
  seconds_t get_time_left() const;
  const Held &get_held() const;
  const std::vector<Order> &get_orders() const;
  const std::vector<Station> &get_stations() const;
};

#endif
