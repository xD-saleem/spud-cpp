#include "JsonService.hpp"

#include <fstream>
#include <iostream>

#include "simdjson.h"

using namespace simdjson;

JsonService::JsonService(const std::string &filename) : filename(filename) {}

void JsonService::create_index_and_parse() {
  int fd = open(filename.c_str(), O_RDONLY);
  if (fd < 0) {
    throw std::runtime_error("Failed to open file");
  }

  struct stat st;
  if (fstat(fd, &st) < 0) {
    close(fd);
    throw std::runtime_error("fstat failed");
  }

  size_t file_size = st.st_size;
  m_file_size = file_size;

  size_t total_size = file_size + simdjson::SIMDJSON_PADDING;

  void *mapped = mmap(NULL, total_size, PROT_READ, MAP_PRIVATE, fd, 0);
  close(fd);

  if (mapped == MAP_FAILED) {
    throw std::runtime_error("mmap failed");
  }

  const char *data = static_cast<const char *>(mapped);
  m_data = data;

  std::vector<uint64_t> offsets;
  offsets.reserve(1 << 20);

  std::vector<char> stack; // tracks '[' and '{'
  bool in_string = false;
  bool escape = false;

  std::cout << "FILE SIZE " << file_size << "\n";

  for (size_t i = 0; i < file_size; i++) {
    char c = data[i];

    // Handle string state
    if (in_string) {
      if (escape) {
        escape = false;
      } else if (c == '\\') {
        escape = true;
      } else if (c == '"') {
        in_string = false;
      }
      continue;
    } else if (c == '"') {
      in_string = true;
      continue;
    }

    // Structural parsing
    if (c == '[' || c == '{') {
      // If this is an object inside an array, record it
      if (c == '{' && !stack.empty() && stack.back() == '[') {
        offsets.push_back(i);
      }
      stack.push_back(c);
    } else if (c == ']' || c == '}') {
      if (!stack.empty()) {
        stack.pop_back();
      }
    }
  }

  std::cout << "offset SIZE " << offsets.size() << "\n";

  m_index = std::move(offsets);
}

std::vector<uint64_t> JsonService::find_keyword_offsets(std::string keyword) {
  std::vector<uint64_t> vec;

  auto count = 0;
  for (auto i = 0; i < m_index.size(); ++i) {
    uint64_t offset = m_index[i];
    std::string_view json_view = get_json_at(offset);

    if (json_view.contains(keyword)) {
      vec.push_back(offset);
    }
  }
  return vec;
}

std::string_view JsonService::get_json_at(uint64_t start) {
  size_t i = start;
  size_t depth = 0;
  bool in_string = false;
  bool escape = false;

  for (; i < m_file_size; i++) {
    char c = m_data[i];

    // Handle string state
    if (in_string) {
      if (escape) {
        escape = false;
      } else if (c == '\\') {
        escape = true;
      } else if (c == '"') {
        in_string = false;
      }
      continue;
    } else {
      if (c == '"') {
        in_string = true;
        continue;
      }
    }

    // Track object depth
    if (c == '{') {
      depth++;
    } else if (c == '}') {
      depth--;
      if (depth == 0) {
        i++; // include closing brace
        break;
      }
    }
  }

  return std::string_view(m_data + start, i - start);
}

bool JsonService::get_offset(size_t index, uint64_t &out) const {
  if (index >= m_index.size())
    return false;
  out = m_index[index];
  return true;
}

void JsonService::export_to_json(const std::vector<uint64_t> &input,
                                 const std::string fileName) {
  std::string result;
  result = "[";

  for (size_t i = 0; i < input.size(); ++i) {
    if (i >= m_index.size()) {
      throw std::out_of_range("m_index too small");
    }

    if (i > 0) {
      result += ",";
    }

    uint64_t offset = m_index[i];
    result += get_json_at(offset);
  }

  result += "]";

  std::cout << result << "\n";
  std::ofstream out(fileName);
  if (!out) {
    throw std::runtime_error("Failed to open output file");
  }

  out << result;
  out.close();
}
