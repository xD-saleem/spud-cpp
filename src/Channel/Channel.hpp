#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <cstddef>
#include <iostream>

template <class T, std::size_t N> class Channel {
public:
  Channel() = default;
  ~Channel() = default;

  void print(const T &value) { std::cout << value << "\n"; }
};

#endif // CHANNEL_HPP
