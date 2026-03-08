

#ifndef JSON_SERVICE_HPP
#define JSON_SERVICE_HPP

#include <cstddef>
#include <string>

class JsonService {
public:
  JsonService();
  /**
   * @brief Counts the number of top-level elements in a JSON string.
   * * @param data The raw JSON character buffer.
   * @param n The length of the buffer.
   * @return size_t The count of elements within the root container.
   */
  static size_t count_top_level_elements(const char *data, size_t n);
  static size_t count_total_size(std::string filename);
};

#endif // JSON_SERVICE_HPP;
