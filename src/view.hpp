#ifndef VIEW_HPP
#define VIEW_HPP

#include <map>
#include <set>
#include <string>
#include <vector>

#include "game_events.hpp"
#include "observer.hpp"
#include "raylib.h"
#include "view_listener.hpp"

// Draws the game. Everything it knows comes from the events of the model.
class View : public IObserver {
private:
  int screenWidth;
  int screenHeight;
  ViewListener *listener;

  std::vector<Texture2D> char_images;
  std::vector<Texture2D> rev_char_images;
  std::set<int> keys_down;

  // Last state received from the model
  pos_x_t player_x = 0;
  pos_y_t player_y = 0;
  speed_t player_speed = 0;
  Held held;
  std::map<entity_id_t, Station> stations;
  entity_id_t target_id = -1;
  std::vector<Order> orders;
  ScoreChanged score{};
  seconds_t time_left = 0;
  GamePhase phase = GamePhase::MENU;
  MessageSent message{};

  // Animation: the drawn position (in pixels) follows the one of the model
  Vector2 drawn_pos{};
  bool is_reversed = false;
  float run_time = 0;
  float message_time = 0;

  void handle(const CharacterPosChanged &event);
  void handle(const CharacterSpeedChanged &event);
  void handle(const HeldChanged &event);
  void handle(const StationChanged &event);
  void handle(const TargetChanged &event);
  void handle(const OrdersChanged &event);
  void handle(const ScoreChanged &event);
  void handle(const TimeChanged &event);
  void handle(const PhaseChanged &event);
  void handle(const MessageSent &event);

  void read_keys();
  void animate(const float dt);

  void draw() const;
  void draw_floor() const;
  void draw_station(const Station &station) const;
  void draw_player() const;
  void draw_hud() const;
  void draw_order(const Order &order, const int x) const;
  void draw_message() const;
  void draw_menu() const;
  void draw_pause() const;
  void draw_game_over() const;
  void draw_centered(const std::string &text, const int y, const int size,
                     const Color color) const;

public:
  View(IObservable &observable);
  ~View() override;
  void setListener(ViewListener *listener);

  // GUI CODE
  void configure();
  void run();
  void update(const GameEvents &event) override;
};

#endif
