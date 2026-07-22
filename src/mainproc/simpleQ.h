/*
 *   This header provides queue wrap for thread safety
 */

#ifndef SIMPLEQ_H
#define SIMPLEQ_H

#include <condition_variable>
#include <mutex>
#include <queue>

#include "writer.h"

template <typename T>
class SimpleQ {
 private:
  std::queue<T> q_;
  std::mutex mutex_;
  std::condition_variable cond_var_;
  bool shutdown_ = false;

 public:
  void push(T& item);
  T pop();
  bool try_pop(T& item);
  void shutdown();
};

#endif