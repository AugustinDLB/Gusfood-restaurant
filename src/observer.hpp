#ifndef OBSERVER_HPP
#define OBSERVER_HPP

#include "game_events.hpp"

class IObservable;

// Attaches itself to the observable for its whole lifetime.
// The observable must outlive it.
class IObserver {

  friend class IObservable; /* Observable needs access to the update function
                               but no one else */

private:
  IObservable &observable;

public:
  IObserver(IObservable &observable);
  IObserver(const IObserver &) = delete;
  IObserver &operator=(const IObserver &) = delete;
  virtual ~IObserver();

protected:
  virtual void update(const GameEvents &event) = 0;
};

#endif
