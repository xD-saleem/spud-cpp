#pragma once

#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <cstddef>
#include <iostream>
#include <mutex>

template <class T, std::size_t N> class Channel {
public:
  std::mutex m;

  Channel() = default;
  ~Channel() = default;

  void send(const T &value) { std::cout << value << "\n"; }

  T recv() {
    m.lock();

    m.unlock();
  }
};

#endif // CHANNEL_HPP
