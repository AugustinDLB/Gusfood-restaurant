#ifndef VIEW_LISTENER_HPP
#define VIEW_LISTENER_HPP

class ViewListener {
public:
  virtual ~ViewListener() = default;
  virtual void key_pressed(const int &key) = 0; // once per press
  virtual void key_held(const int &key) = 0;    // each frame while it is down
  virtual void frame_elapsed(const float &dt) = 0;
};

#endif
