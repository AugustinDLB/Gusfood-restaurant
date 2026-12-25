#include <iostream>

#include "map.hpp"

Map::Map() { map_init(); }

void Map::map_init() {
  for (pos_x_t x = 0; x < MAP_X_SIZE; x++) {
    for (pos_y_t y = 0; y < MAP_Y_SIZE; y++) {
      const bool is_border =
          x == 0 || x == MAP_X_SIZE - 1 || y == 0 || y == MAP_Y_SIZE - 1;
      map[x][y] = is_border ? MapState::BORDER : MapState::FREE;
    }
  }
}

void Map::print_map() const {
  for (pos_y_t y = 0; y < MAP_Y_SIZE; y++) {
    for (pos_x_t x = 0; x < MAP_X_SIZE; x++) {
      switch (map[x][y]) {
      case MapState::BORDER:
        std::cout << '/';
        break;
      case MapState::PLAYER:
        std::cout << 'x';
        break;
      case MapState::STATION:
        std::cout << '#';
        break;
      case MapState::FREE:
        std::cout << '_';
        break;
      }
    }
    std::cout << '\n';
  }
  std::cout << std::endl;
}

bool Map::is_area_clear(const pos_x_t &pos_x, const pos_y_t &pos_y,
                        const obj_size_t &sz) const {
  for (pos_x_t x = pos_x - sz; x < pos_x + sz; x++) {
    for (pos_y_t y = pos_y - sz; y < pos_y + sz; y++) {
      if (is_out_of_map(x, y) || map[x][y] != MapState::FREE)
        return false;
    }
  }
  return true;
}

bool Map::is_out_of_map(const pos_x_t &x, const pos_y_t &y) const {
  return x >= MAP_X_SIZE || y >= MAP_Y_SIZE || x < 0 || y < 0;
}

void Map::set_area(const pos_x_t &pos_x, const pos_y_t &pos_y,
                   const obj_size_t &sz, const MapState map_state) {
  for (pos_x_t x = pos_x - sz; x < pos_x + sz; x++) {
    for (pos_y_t y = pos_y - sz; y < pos_y + sz; y++) {
      if (!is_out_of_map(x, y))
        map[x][y] = map_state;
    }
  }
}
