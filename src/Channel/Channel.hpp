#pragma once

#include <condition_variable>
#include <queue>

#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <cstddef>
#include <mutex>

template <typename T> class Channel {
  std::queue<T> queue;
  std::mutex mtx;
  std::condition_variable cv;
  bool closed = false;

public:
  void push(T item) {
    {
      std::lock_guard<std::mutex> lock(mtx);
      queue.push(item);
    }
    cv.notify_one();
  }

  // bool pop() {
  bool pop(T &out_item) {
    std::unique_lock<std::mutex> lock(mtx);

    cv.wait(lock, [this]() { return !queue.empty() || closed; });

    if (queue.empty() && closed)
      return false;

    out_item = queue.front();
    queue.pop();
    return true;
  }

  void close() {
    {
      std::lock_guard<std::mutex> lock(mtx);
      closed = true;
    }
    cv.notify_all();
  }
};
#endif // CHANNEL_HPP
