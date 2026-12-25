#ifndef MAP_HPP
#define MAP_HPP

#include "types.hpp"

enum class MapState { PLAYER, BORDER, STATION, FREE };

#define MAP_X_SIZE 80
#define MAP_Y_SIZE 40

// Occupancy grid, used for collisions.
class Map {
private:
  MapState map[MAP_X_SIZE][MAP_Y_SIZE];

public:
  Map();
  void map_init();
  void print_map() const; // debug helper
  // An area is the square [pos - size, pos + size[ on both axes.
  bool is_area_clear(const pos_x_t &x, const pos_y_t &y,
                     const obj_size_t &sz) const;
  bool is_out_of_map(const pos_x_t &x, const pos_y_t &y) const;
  void set_area(const pos_x_t &x, const pos_y_t &y, const obj_size_t &sz,
                const MapState map_state);
};

#endif
