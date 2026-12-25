#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "game_rules.hpp"
#include "gusfood_config.h"
#include "map.hpp"
#include "view.hpp"

namespace {

constexpr float CHARACTER_HEIGHT = 125;
constexpr float RUN_IMAGES_PER_SECOND = 14;
constexpr float MESSAGE_DURATION = 2.5f;
constexpr int ORDER_WIDTH = 235;

const Color FLOOR_LIGHT = {236, 226, 208, 255};
const Color FLOOR_DARK = {224, 211, 189, 255};
const Color WALL = {92, 72, 62, 255};
const Color PANEL = {45, 38, 48, 255};
const Color COUNTER = {166, 124, 90, 255};
const Color COUNTER_EDGE = {120, 85, 60, 255};
const Color STEEL = {120, 128, 138, 255};
const Color GOOD = {70, 160, 80, 255};
const Color BAD = {205, 65, 55, 255};
const Color RAW_MEAT = {214, 92, 92, 255};
const Color COOKED_MEAT = {125, 72, 42, 255};

Vector2 to_pixels(const pos_x_t x, const pos_y_t y) {
  return {static_cast<float>(x * CELL_SIZE),
          static_cast<float>(HUD_HEIGHT + y * CELL_SIZE)};
}

void draw_steak(const Vector2 c, const float r, const Color color) {
  DrawEllipse(c.x, c.y, r, r * 0.7f, color);
  DrawEllipseLines(c.x, c.y, r, r * 0.7f, Fade(BLACK, 0.5f));
}

// `r` is about half the size of the drawing
void draw_ingredient(const Ingredient ingredient, const Preparation state,
                     const Vector2 c, const float r) {
  if (state == Preparation::BURNT) {
    draw_steak(c, r, {35, 30, 30, 255});
    return;
  }
  const bool is_ready = state == Preparation::READY;
  switch (ingredient) {
  case Ingredient::BREAD: {
    const Rectangle loaf = {c.x - r, c.y - r * 0.6f, 2 * r, 1.2f * r};
    DrawRectangleRounded(loaf, 0.7f, 8, {222, 165, 90, 255});
    for (int i = -1; i <= 1; i++)
      DrawLineEx({c.x + (i * 0.5f - 0.1f) * r, c.y + 0.25f * r},
                 {c.x + (i * 0.5f + 0.1f) * r, c.y - 0.25f * r}, r * 0.12f,
                 {170, 110, 50, 255});
    break;
  }
  case Ingredient::STEAK:
    draw_steak(c, r, is_ready ? COOKED_MEAT : RAW_MEAT);
    if (is_ready) {
      for (int i = -1; i <= 1; i++)
        DrawLineEx({c.x + (i * 0.4f - 0.15f) * r, c.y + 0.35f * r},
                   {c.x + (i * 0.4f + 0.15f) * r, c.y - 0.35f * r}, r * 0.1f,
                   {70, 38, 20, 255});
    } else {
      DrawCircleV({c.x + r * 0.35f, c.y - r * 0.1f}, r * 0.2f,
                  {250, 225, 215, 255});
    }
    break;
  case Ingredient::LETTUCE:
    if (is_ready) { // shredded
      for (int i = -2; i <= 2; i++)
        DrawEllipse(c.x + i * r * 0.38f, c.y + (i % 2 == 0 ? -1 : 1) * r * 0.2f,
                    r * 0.3f, r * 0.45f,
                    i % 2 == 0 ? Color{120, 195, 80, 255}
                               : Color{85, 165, 60, 255});
    } else {
      DrawCircleV(c, r * 0.9f, {85, 165, 60, 255});
      DrawCircleV(c, r * 0.6f, {120, 195, 80, 255});
      DrawCircleV(c, r * 0.3f, {175, 225, 130, 255});
    }
    break;
  case Ingredient::TOMATO:
    if (is_ready) { // two slices
      for (int i = -1; i <= 1; i += 2) {
        const Vector2 s = {c.x + i * r * 0.45f, c.y + i * r * 0.15f};
        DrawCircleV(s, r * 0.55f, {205, 50, 40, 255});
        DrawCircleV(s, r * 0.4f, {240, 125, 95, 255});
        DrawCircleV(s, r * 0.12f, {205, 50, 40, 255});
      }
    } else {
      DrawCircleV(c, r * 0.85f, {215, 50, 40, 255});
      DrawCircleV({c.x - r * 0.3f, c.y - r * 0.3f}, r * 0.18f,
                  {245, 140, 125, 255});
      DrawPoly({c.x, c.y - r * 0.7f}, 5, r * 0.3f, 0, {70, 140, 50, 255});
    }
    break;
  }
}

void draw_dish(const Dish &dish, const Vector2 c, const float r) {
  DrawCircleV(c, r, RAYWHITE);
  DrawCircleLinesV(c, r, GRAY);
  DrawCircleLinesV(c, r * 0.8f, LIGHTGRAY);
  // Ingredients are spread around the center
  const int count = static_cast<int>(dish.size());
  int i = 0;
  for (const Ingredient ingredient : dish) {
    const float angle = 2 * PI * i++ / count - PI / 2;
    const float offset = count == 1 ? 0 : r * 0.45f;
    draw_ingredient(
        ingredient, Preparation::READY,
        {c.x + std::cos(angle) * offset, c.y + std::sin(angle) * offset},
        count == 1 ? r * 0.6f : r * 0.4f);
  }
}

void draw_bar(const Rectangle area, const float ratio, const Color color) {
  DrawRectangleRec(area, Fade(BLACK, 0.45f));
  DrawRectangleRec({area.x, area.y,
                    area.width * std::min(1.0f, std::max(0.0f, ratio)),
                    area.height},
                   color);
}

void draw_label(const char *text, const Vector2 station, const bool is_below) {
  const int size = 20;
  const float x = station.x - MeasureText(text, size) / 2.0f;
  const float y = is_below ? station.y + 46 : station.y - 64;
  DrawText(text, static_cast<int>(x), static_cast<int>(y), size, PANEL);
}

std::vector<Texture2D> load_images(const std::string &folder,
                                   const std::string &prefix) {
  std::vector<Texture2D> images;
  for (int i = 1; i <= CHARACTER_IMAGES_AMOUNT; i++) {
    const std::string path =
        folder + "/" + prefix + "run_" + std::to_string(i) + "_d.png";
    Texture2D image = LoadTexture(path.c_str());
    if (image.id == 0)
      throw std::runtime_error("Cannot load " + path);
    // The images are much bigger than on the screen
    GenTextureMipmaps(&image);
    SetTextureFilter(image, TEXTURE_FILTER_TRILINEAR);
    images.push_back(image);
  }
  return images;
}

} // namespace

View::View(IObservable &observable)
    : IObserver(observable), screenWidth(MAP_X_SIZE * CELL_SIZE),
      screenHeight(HUD_HEIGHT + MAP_Y_SIZE * CELL_SIZE), listener(nullptr) {}

View::~View() {
  if (!IsWindowReady())
    return;
  for (const Texture2D &image : char_images)
    UnloadTexture(image);
  for (const Texture2D &image : rev_char_images)
    UnloadTexture(image);
  CloseWindow();
}

void View::setListener(ViewListener *listener) { this->listener = listener; }

void View::configure() {
  SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
  InitWindow(screenWidth, screenHeight, "Gusfood restaurant");
  if (!IsWindowReady())
    throw std::runtime_error("Cannot open the window");
  SetTargetFPS(60);

  ChangeDirectory(GetApplicationDirectory()); // that is where the images are
  char_images = load_images(CHARACTER_PATH, "");
  rev_char_images = load_images(REVERSED_CHARACTER_PATH, "rev_");
}

void View::run() {
  while (!WindowShouldClose()) { // close button or ESC key
    // A frozen window must not make the game jump forward
    const float dt = std::min(GetFrameTime(), 0.1f);
    read_keys();
    if (listener != nullptr)
      listener->frame_elapsed(dt);
    animate(dt);

    BeginDrawing();
    draw();
    EndDrawing();
  }
}

void View::read_keys() {
  for (int key = GetKeyPressed(); key != KEY_NULL; key = GetKeyPressed()) {
    keys_down.insert(key);
    if (listener != nullptr)
      listener->key_pressed(key);
  }
  for (auto it = keys_down.begin(); it != keys_down.end();) {
    // Called at least once, even if the key is already released
    if (listener != nullptr)
      listener->key_held(*it);
    it = IsKeyDown(*it) ? std::next(it) : keys_down.erase(it);
  }
}

// ------------------------------------------------------- events of the model

void View::update(const GameEvents &event) {
  std::visit([this](const auto &e) { handle(e); }, event);
}

void View::handle(const CharacterPosChanged &event) {
  if (event.x != player_x)
    is_reversed = event.x < player_x;
  player_x = event.x;
  player_y = event.y;
}
void View::handle(const CharacterSpeedChanged &event) {
  player_speed = event.speed;
}
void View::handle(const HeldChanged &event) { held = event.held; }
void View::handle(const StationChanged &event) {
  stations[event.station.entity.get_id()] = event.station;
}
void View::handle(const TargetChanged &event) { target_id = event.station_id; }
void View::handle(const OrdersChanged &event) { orders = event.orders; }
void View::handle(const ScoreChanged &event) { score = event; }
void View::handle(const TimeChanged &event) { time_left = event.remaining; }
void View::handle(const PhaseChanged &event) {
  // A new game starts: no slide from the previous position
  if (event.phase == GamePhase::PLAYING && phase != GamePhase::PAUSED) {
    drawn_pos = to_pixels(player_x, player_y);
    message_time = 0;
    is_reversed = false;
  }
  phase = event.phase;
}
void View::handle(const MessageSent &event) {
  message = event;
  message_time = MESSAGE_DURATION;
}

void View::animate(const float dt) {
  if (phase != GamePhase::PLAYING)
    return;
  message_time = std::max(0.0f, message_time - dt);

  const Vector2 goal = to_pixels(player_x, player_y);
  const float dx = goal.x - drawn_pos.x;
  const float dy = goal.y - drawn_pos.y;
  const float distance = std::sqrt(dx * dx + dy * dy);
  if (distance < 0.5f) {
    drawn_pos = goal;
    run_time = 0;
    return;
  }
  // Slightly faster than the model, not to be left behind
  const float step =
      std::min(distance, 1.1f * player_speed * CELL_SIZE * dt);
  drawn_pos.x += dx / distance * step;
  drawn_pos.y += dy / distance * step;
  run_time += dt;
}

// ------------------------------------------------------------------ drawing

void View::draw() const {
  ClearBackground(WALL);
  if (phase == GamePhase::MENU) {
    draw_menu();
    return;
  }
  draw_floor();
  // The player hides the stations behind and is hidden by the ones in front
  for (const auto &[id, station] : stations) {
    if (to_pixels(0, station.entity.get_pos_y()).y <= drawn_pos.y)
      draw_station(station);
  }
  draw_player();
  for (const auto &[id, station] : stations) {
    if (to_pixels(0, station.entity.get_pos_y()).y > drawn_pos.y)
      draw_station(station);
  }
  if (phase == GamePhase::PLAYING)
    draw_message();
  draw_hud();
  if (phase == GamePhase::PAUSED)
    draw_pause();
  else if (phase == GamePhase::GAME_OVER)
    draw_game_over();
}

void View::draw_floor() const {
  const int tile = 4 * CELL_SIZE;
  for (int x = 0; x * tile < screenWidth; x++) {
    for (int y = 0; y * tile < screenHeight - HUD_HEIGHT; y++)
      DrawRectangle(x * tile, HUD_HEIGHT + y * tile, tile, tile,
                    (x + y) % 2 == 0 ? FLOOR_LIGHT : FLOOR_DARK);
  }
  DrawRectangleLinesEx({0, static_cast<float>(HUD_HEIGHT),
                        static_cast<float>(screenWidth),
                        static_cast<float>(screenHeight - HUD_HEIGHT)},
                       CELL_SIZE, WALL);
}

void View::draw_station(const Station &station) const {
  const Vector2 c =
      to_pixels(station.entity.get_pos_x(), station.entity.get_pos_y());
  const float half =
      static_cast<float>(station.entity.get_obj_size() * CELL_SIZE);
  const Rectangle box = {c.x - half, c.y - half, 2 * half, 2 * half};
  const Rectangle bar = {c.x - half + 8, c.y + half - 14, 2 * half - 16, 8};
  const bool is_top = station.entity.get_pos_y() < MAP_Y_SIZE / 2;

  DrawRectangleRounded(box, 0.15f, 6, COUNTER);

  switch (station.type) {
  case StationType::CRATE:
    DrawRectangleRec({box.x + 8, box.y + 8, box.width - 16, box.height - 16},
                     COUNTER_EDGE);
    draw_ingredient(station.ingredient,
                    fresh_item(station.ingredient).preparation, c, 24);
    draw_label(ingredient_name(station.ingredient).c_str(), c, is_top);
    break;

  case StationType::CUTTING_BOARD:
    DrawRectangleRounded(
        {box.x + 8, box.y + 14, box.width - 16, box.height - 28}, 0.2f, 6,
        {240, 214, 165, 255});
    if (station.item) {
      draw_ingredient(station.item->ingredient, station.item->preparation, c,
                      22);
      if (station.item->preparation == Preparation::RAW)
        draw_bar(bar, station.elapsed / rules::CHOP_TIME, GOOD);
    } else { // a knife
      DrawRectangleRec({c.x - 24, c.y - 5, 30, 10}, LIGHTGRAY);
      DrawRectangleRec({c.x + 6, c.y - 4, 18, 7}, PANEL);
    }
    draw_label("Board", c, is_top);
    break;

  case StationType::STOVE: {
    DrawRectangleRounded(box, 0.15f, 6, STEEL);
    DrawCircleV(c, 32, PANEL);
    DrawCircleV(c, 26, station.item ? Color{230, 100, 40, 255} : DARKGRAY);
    if (station.item) {
      DrawCircleV(c, 23, {50, 50, 55, 255});
      draw_ingredient(station.item->ingredient, station.item->preparation, c,
                      18);
      if (station.item->preparation == Preparation::RAW)
        draw_bar(bar, station.elapsed / rules::COOK_TIME, GOOD);
      else if (station.item->preparation == Preparation::READY)
        draw_bar(bar,
                 (station.elapsed - rules::COOK_TIME) /
                     (rules::BURN_TIME - rules::COOK_TIME),
                 BAD);
    }
    draw_label("Stove", c, is_top);
    break;
  }

  case StationType::PLATE:
    draw_dish(station.dish, c, 32);
    break;

  case StationType::TRASH:
    DrawRectangleRounded(box, 0.15f, 6, STEEL);
    DrawCircleV(c, 30, PANEL);
    DrawCircleV(c, 24, BLACK);
    draw_label("Trash", c, is_top);
    break;

  case StationType::DELIVERY:
    DrawRectangleRounded(box, 0.15f, 6, GOOD);
    DrawTriangle({c.x - 22, c.y - 8}, {c.x, c.y + 22}, {c.x + 22, c.y - 8},
                 RAYWHITE);
    DrawRectangleRec({c.x - 9, c.y - 26, 18, 20}, RAYWHITE);
    draw_label("Delivery", c, is_top);
    break;
  }

  const bool is_target =
      station.entity.get_id() == target_id && phase == GamePhase::PLAYING;
  DrawRectangleLinesEx(box, is_target ? 5.0f : 2.0f,
                       is_target ? GOLD : COUNTER_EDGE);
}

void View::draw_player() const {
  if (char_images.empty())
    return;
  const std::size_t index =
      static_cast<std::size_t>(run_time * RUN_IMAGES_PER_SECOND) %
      char_images.size();
  const Texture2D &image =
      is_reversed ? rev_char_images[index] : char_images[index];

  const float feet = drawn_pos.y + rules::PLAYER_SIZE * CELL_SIZE;
  const float scale = CHARACTER_HEIGHT / 670; // same for all the images
  // Some images have a stray line on their last rows
  const Rectangle source = {0, 0, static_cast<float>(image.width),
                            static_cast<float>(image.height - 4)};
  const float width = source.width * scale;
  const float height = source.height * scale;
  DrawEllipse(drawn_pos.x, feet - 4, 34, 9, Fade(BLACK, 0.2f));
  DrawTexturePro(image, source,
                 {drawn_pos.x - width / 2, feet - height, width, height},
                 {0, 0}, 0, WHITE);

  // What the player carries, in front of it
  const Vector2 hands = {drawn_pos.x + (is_reversed ? -36.0f : 36.0f),
                         feet - 45};
  if (const Item *item = std::get_if<Item>(&held))
    draw_ingredient(item->ingredient, item->preparation, hands, 18);
  else if (const Dish *dish = std::get_if<Dish>(&held))
    draw_dish(*dish, hands, 24);
}

void View::draw_hud() const {
  DrawRectangle(0, 0, screenWidth, HUD_HEIGHT, PANEL);

  const int seconds = static_cast<int>(std::ceil(time_left));
  DrawText("TIME", 24, 14, 20, LIGHTGRAY);
  DrawText(TextFormat("%d:%02d", seconds / 60, seconds % 60), 24, 40, 44,
           seconds <= 20 ? BAD : RAYWHITE);
  DrawText("SCORE", 170, 14, 20, LIGHTGRAY);
  DrawText(TextFormat("%d", score.score), 170, 40, 44, GOLD);
  DrawText("ORDERS", 320, 14, 20, LIGHTGRAY);
  DrawText(TextFormat("%d served", score.served), 320, 42, 20, RAYWHITE);
  DrawText(TextFormat("%d missed", score.missed), 320, 68, 20, RAYWHITE);

  int x = screenWidth - static_cast<int>(rules::MAX_ORDERS) *
                            (ORDER_WIDTH + 10);
  for (const Order &order : orders) {
    draw_order(order, x);
    x += ORDER_WIDTH + 10;
  }
}

void View::draw_order(const Order &order, const int x) const {
  const float ratio = order.remaining / order.patience;
  const Rectangle card = {static_cast<float>(x), 8,
                          static_cast<float>(ORDER_WIDTH),
                          static_cast<float>(HUD_HEIGHT - 16)};
  DrawRectangleRounded(card, 0.1f, 6, RAYWHITE);
  DrawText(order.recipe.name.c_str(), x + 12, 15, 20, PANEL);
  float icon_x = card.x + 32;
  for (const Ingredient ingredient : order.recipe.ingredients) {
    draw_ingredient(ingredient, Preparation::READY, {icon_x, 56}, 16);
    icon_x += 48;
  }
  draw_bar({card.x + 10, card.y + card.height - 12, card.width - 20, 7}, ratio,
           ratio > 0.5f ? GOOD : (ratio > 0.25f ? ORANGE : BAD));
}

void View::draw_message() const {
  if (message_time <= 0)
    return;
  const int size = 28;
  const float alpha = std::min(1.0f, message_time * 2);
  const int width = MeasureText(message.text.c_str(), size) + 40;
  const Rectangle box = {(screenWidth - width) / 2.0f, HUD_HEIGHT + 200.0f,
                         static_cast<float>(width), 48};
  DrawRectangleRounded(box, 0.4f, 8,
                       Fade(message.is_good ? GOOD : PANEL, 0.9f * alpha));
  draw_centered(message.text, static_cast<int>(box.y) + 10, size,
                Fade(RAYWHITE, alpha));
}

void View::draw_menu() const {
  draw_centered("GUSFOOD RESTAURANT", 70, 72, GOLD);
  draw_centered("Serve as many customers as you can before the time runs out!",
                165, 28, RAYWHITE);

  const char *steps[] = {
      "1.  Take an ingredient from a crate",
      "2.  Chop vegetables on a board (stay next to it), cook steaks on a stove",
      "3.  Gather the ingredients on a plate, in the middle of the kitchen",
      "4.  Take the plate and bring it to the delivery",
  };
  int y = 240;
  for (const char *step : steps) {
    DrawText(step, 260, y, 26, RAYWHITE);
    y += 42;
  }
  DrawText("Be fast: quick deliveries earn a bonus, and steaks burn!", 260, y,
           26, ORANGE);

  int x = 130;
  for (const Recipe &recipe : all_recipes()) {
    const Rectangle card = {static_cast<float>(x), 500, 252, 170};
    DrawRectangleRounded(card, 0.1f, 6, RAYWHITE);
    DrawText(recipe.name.c_str(), x + 14, 514, 22, PANEL);
    DrawText(TextFormat("%d pts", recipe.points), x + 14, 640, 20, GOOD);
    draw_dish(recipe.ingredients, {card.x + card.width / 2 + 20, 598}, 48);
    x += 272;
  }

  draw_centered("Move: arrows or WASD / ZQSD     Use: SPACE or E     "
                "Pause: P     Quit: ESC",
                720, 24, LIGHTGRAY);
  draw_centered("Press ENTER to open the restaurant", 790, 40, GOLD);
}

void View::draw_pause() const {
  DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.6f));
  draw_centered("PAUSE", 360, 80, RAYWHITE);
  draw_centered("Press P to go on", 460, 30, LIGHTGRAY);
}

void View::draw_game_over() const {
  DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.75f));
  draw_centered("The restaurant is closed", 220, 60, RAYWHITE);
  draw_centered(TextFormat("Score: %d", score.score), 330, 70, GOLD);
  draw_centered(TextFormat("Best score: %d", score.best), 420, 32, LIGHTGRAY);
  draw_centered(TextFormat("%d served, %d missed", score.served, score.missed),
                480, 32, RAYWHITE);
  draw_centered("Press ENTER to play again", 600, 36, GOLD);
}

void View::draw_centered(const std::string &text, const int y, const int size,
                         const Color color) const {
  DrawText(text.c_str(), (screenWidth - MeasureText(text.c_str(), size)) / 2, y,
           size, color);
}
