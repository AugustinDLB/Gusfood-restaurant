#include "observer.hpp"
#include "observable.hpp"

IObserver::IObserver(IObservable &observable) : observable(observable) {
  this->observable.Attach(*this);
}

IObserver::~IObserver() { observable.Detach(*this); }
