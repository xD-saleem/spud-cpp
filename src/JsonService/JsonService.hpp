
#ifndef JSON_SERVICE_HPP
#define JSON_SERVICE_HPP

#include <cstdint>
#include <string>
#include <vector>

class JsonService {
public:
  JsonService(const std::string &filename);

  void create_index_and_parse();
  std::vector<uint64_t> m_index;

  std::string_view get_json_at(uint64_t start);

  std::vector<uint64_t> find_keyword_offsets(std::string keyword);

  bool get_offset(size_t index, uint64_t &out) const;

  void export_to_json(const std::vector<uint64_t> &input,
                      const std::string fileName);

private:
  std::string filename;

  size_t m_file_size = 0;

  const char *m_data = nullptr;
};

#endif // JSON_SERVICE_HPP
