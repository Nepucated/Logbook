#include "simpleQ.h"

// lock_guad -> lock -> push -> unlock -> notify
template <typename T>
void SimpleQ<T>::push(T& item) {
  {
    std::lock_guard lock(mutex_);
    q_.push(std::move(item));
  }
  cond_var_.notify_one();
}

// not used
template <typename T>
T SimpleQ<T>::pop() {
  std::unique_lock lock(mutex_);
  cond_var_.wait(lock, [this] { return !q_.empty(); });
  T item = std::move(q_.front());
  q_.pop();
  return item;
}

// try_pop for work in cycle, unique_lock and wait provides safety
template <typename T>
bool SimpleQ<T>::try_pop(T& item) {
  std::unique_lock lock(mutex_);
  cond_var_.wait(lock, [this] { return !q_.empty() || shutdown_; });
  if (q_.empty()) return false;
  item = std::move(q_.front());
  q_.pop();
  return true;
}

// not necessary, but ...
template <typename T>
void SimpleQ<T>::shutdown() {
  {
    std::lock_guard lock(mutex_);
    shutdown_ = true;
  }
  cond_var_.notify_all();
}

// pre-declaration for compilation purposes
template class SimpleQ<LogEntry>;