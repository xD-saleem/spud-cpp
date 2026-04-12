
#ifndef JSON_SERVICE_HPP
#define JSON_SERVICE_HPP

#include <string>
#include <vector>

#include "simdjson.h"
using namespace simdjson;

class JsonService {
public:
  const char *m_data = nullptr;
  size_t m_file_size = 0;
  std::vector<uint64_t> m_index;

  JsonService(const std::string &filename);
  size_t count_top_level_elements(const char *data, size_t n);

  bool get_offset(size_t index, uint64_t &out) const;

  void count_value(ondemand::value val, std::string keyword, size_t *count);

  std::optional<std::string> get_uuid_at(uint64_t offset);

  size_t count_total_size();
  void create_index_and_parse();
  void find(const std::string &keyword);
  std::string_view get_json_at(uint64_t start);

private:
  simdjson::ondemand::parser parser;
  simdjson::ondemand::document doc;
  simdjson::padded_string json_data;
  std::string filename;
};

#endif // JSON_SERVICE_HPP
