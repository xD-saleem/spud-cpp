#pragma once

#include <optional>
#include <vector>
#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <cstddef>
#include <mutex>

template <class T, std::size_t N> class Channel {
public:
  std::mutex m;
  std::vector<T> values;

  Channel() = default;
  ~Channel() = default;

  void send(const T &value) { values.push_back(value); }

  T recv() {
    std::scoped_lock lock(m);

    if (!values.empty()) {
      auto value = values.back();
      values.pop_back(); // Or values.erase(std::prev(values.end()));
      return value;
    }

    return T{}; // Or return std::optional<T>
  }
};

#endif // CHANNEL_HPP
