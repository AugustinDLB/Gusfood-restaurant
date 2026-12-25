#ifndef OBSERVABLE_HPP
#define OBSERVABLE_HPP

#include <list>

#include "game_events.hpp"

class IObserver;

class IObservable {
private:
  std::list<IObserver *> list_observers;

public:
  void Attach(IObserver &observer);
  void Detach(IObserver &observer);
  virtual ~IObservable() = default;

protected:
  void notify(const GameEvents &event);
};

#endif
