
#ifndef JSON_SERVICE_HPP
#define JSON_SERVICE_HPP

#include <string>
#include <string_view>
#include <vector>

class JsonService {
public:
  JsonService(const std::string &filename);

  /**
   * @brief Counts the number of top-level elements in a JSON string.
   * @param data The raw JSON character buffer.
   * @param n The length of the buffer.
   * @return size_t The count of elements within the root container.
   */
  size_t count_top_level_elements(const char *data, size_t n);
  size_t count_total_size();
  std::vector<std::string_view> create_index_and_parse();
  void find(const std::string &keyword);

private:
  std::string filename;
};

#endif // JSON_SERVICE_HPP
