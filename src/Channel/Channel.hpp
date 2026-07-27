#pragma once

#include <condition_variable>
#include <queue>

#ifndef CHANNEL_HPP
#define CHANNEL_HPP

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

  std::optional<T> pop() {
    std::unique_lock<std::mutex> lock(mtx);

    cv.wait(lock, [this] { return !queue.empty() || closed; });

    if (queue.empty() && closed)
      return std::nullopt;

    T item = std::move(queue.front());
    queue.pop();

    return item;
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
