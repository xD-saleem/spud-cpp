
#ifndef JSON_SERVICE_HPP
#define JSON_SERVICE_HPP

#include <string>
#include <string_view>
#include <vector>

#include "simdjson.h"
using namespace simdjson;

struct JsonSlice {
  const char *ptr;
  size_t len;
};

class JsonService {
public:
  JsonService(const std::string &filename);
  size_t count_top_level_elements(const char *data, size_t n);

  void count_value(ondemand::value val, std::string keyword, size_t *count);

  size_t count_total_size();
  // std::vector<std::string_view> create_index_and_parse();

  std::vector<JsonSlice> create_index_and_parse();
  void find(const std::string &keyword);

private:
  simdjson::ondemand::parser parser;
  simdjson::ondemand::document doc;
  simdjson::padded_string json_data;
  std::string filename;
};

#endif // JSON_SERVICE_HPP
