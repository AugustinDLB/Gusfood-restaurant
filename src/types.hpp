#ifndef TYPES_H
#define TYPES_H

// Positions and sizes are expressed in map cells (see map.hpp).
using pos_x_t = int;
using pos_y_t = int;
using mov_x_t = pos_x_t;
using mov_y_t = pos_y_t;
using obj_size_t = int; // half the side of the square taken on the map
using speed_t = int;    // cells per second
// Not "id_t": POSIX systems already define that name.
using entity_id_t = int;
using seconds_t = float;
using score_t = int;

#endif
