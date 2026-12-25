#include "observable.hpp"
#include "observer.hpp"

void IObservable::notify(const GameEvents &event) {
  for (IObserver *observer : list_observers)
    observer->update(event);
}

void IObservable::Attach(IObserver &observer) {
  list_observers.push_back(&observer);
}

void IObservable::Detach(IObserver &observer) {
  list_observers.remove(&observer);
}
