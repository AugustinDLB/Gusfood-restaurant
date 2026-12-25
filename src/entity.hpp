#ifndef ENTITY_HPP
#define ENTITY_HPP

#include "types.hpp"

// Anything that takes a square area on the map.
class Entity {
private:
  pos_x_t pos_x = 0;
  pos_y_t pos_y = 0;
  entity_id_t id = -1;
  obj_size_t obj_size = 0;
  speed_t speed = 0;

public:
  Entity() = default;
  Entity(const pos_x_t &x, const pos_y_t &y, const obj_size_t &sz,
         const speed_t &s);
  pos_x_t get_pos_x() const;
  pos_y_t get_pos_y() const;
  obj_size_t get_obj_size() const;
  entity_id_t get_id() const;
  speed_t get_speed() const;
  void set_speed(const speed_t s);
  void set_pos_x(const pos_x_t &x);
  void set_pos_y(const pos_y_t &y);
};

#endif
