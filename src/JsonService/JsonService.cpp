#include "JsonService.hpp"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cctype>
#include <iostream>

#include "simdjson.h"

using namespace simdjson;

JsonService::JsonService(const std::string &filename) : filename(filename) {}

void JsonService::find(const std::string &keyword) {
  std::cout << "@@@ KEYWORD IS " << keyword << "\n";
  size_t count = 0;
  doc.rewind();
  count_value(doc, keyword, &count);
  std::cout << "COUNT  " << count << "\n";
}

std::vector<uint64_t> build_index(const char *data, size_t size) {
  std::vector<uint64_t> offsets;
  offsets.reserve(1 << 20); // pre-allocate (adjust as needed)

  size_t depth = 0;
  bool in_string = false;
  bool escape = false;

  for (size_t i = 0; i < size; i++) {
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
    } else {
      if (c == '"') {
        in_string = true;
        continue;
      }
    }

    // Structural handling (only when NOT in string)
    if (c == '{') {
      if (depth == 1) {
        offsets.push_back(i); // start of object inside array
      }
      depth++;
    } else if (c == '}') {
      depth--;
    }
  }

  return offsets;
}

void JsonService::create_index_and_parse() {
  int fd = open(filename.c_str(), O_RDONLY);
  if (fd < 0) {
    throw std::runtime_error("Failed to open file");
  }

  struct stat st;
  fstat(fd, &st);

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

  size_t depth = 0;
  bool in_string = false;
  bool escape = false;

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

    // Track both arrays and objects
    if (c == '[' || c == '{') {
      // ✅ FIX: detect object inside top-level array
      if (c == '{' && depth == 1) {
        offsets.push_back(i);
      }
      depth++;
    } else if (c == ']' || c == '}') {
      depth--;
    }
  }

  m_index = std::move(offsets);
}

void JsonService::count_value(ondemand::value val, std::string keyword,
                              size_t *count) {
  auto type = val.type().value();

  switch (type) {
  case ondemand::json_type::string: {
    std::string_view s = val.get_string().value();

    std::string lower_s;
    lower_s.reserve(s.size());

    std::transform(s.begin(), s.end(), std::back_inserter(lower_s),
                   [](unsigned char c) { return std::tolower(c); });

    // TODO: use contains and use lowercase
    //  if (lower_s.contains(keyword)) {
    //    (*count)++;
    //  }
    if (s.find(keyword) != std::string_view::npos) {
      (*count)++;
    }
    break;
  }

  case ondemand::json_type::object: {
    for (auto field : val.get_object()) {
      // check key
      std::string_view key = field.unescaped_key().value();
      if (key.find(keyword) != std::string_view::npos) {
        (*count)++;
      }

      ondemand::value child;
      if (!field.value().get(child)) {
        count_value(child, keyword, count);
      }
    }
    break;
  }

  case ondemand::json_type::array: {
    for (auto element : val.get_array()) {
      count_value(element.value(), keyword, count);
    }
    break;
  }

  default:
    break;
  }
}

size_t JsonService::count_total_size() {
  ondemand::parser parser;
  padded_string json = padded_string::load(filename);
  auto jsonSize = json.size();
  return jsonSize;
}

size_t JsonService::count_top_level_elements(const char *data, size_t n) {
  size_t element_count = 0;
  int depth = 0;
  bool in_string = false;
  bool escape = false;
  bool value_started = false;

  for (size_t i = 0; i < n; ++i) {
    char c = data[i];

    // Handle string literals and escapes
    if (in_string) {
      if (!escape && c == '\\') {
        escape = true;
      } else {
        if (!escape && c == '"') {
          in_string = false;
        }
        escape = false;
      }
      continue;
    } else if (c == '"') {
      in_string = true;
      value_started = true;
      continue;
    }

    // Handle nesting depth
    if (c == '[' || c == '{') {
      depth++;
      if (depth == 2)
        value_started = false;
    } else if (c == ']' || c == '}') {
      // Close an element if we are returning to root level
      if (depth == 1 && value_started) {
        element_count++;
        value_started = false;
      }
      depth--;
    }

    // Logical tracking at the first nesting level
    if (depth == 1) {
      if (c == ',') {
        if (value_started) {
          element_count++;
          value_started = false;
        }
      } else if (!std::isspace(static_cast<unsigned char>(c)) && c != '[' &&
                 c != '{') {
        value_started = true;
      }
    }
  }

  return element_count;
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

std::optional<std::string> JsonService::get_uuid_at(uint64_t offset) {
  simdjson::ondemand::parser parser;

  auto doc = parser.iterate(m_data + offset, m_file_size - offset);
  simdjson::ondemand::object obj = doc.get_object();

  auto uuid_field = obj["uuid"];
  if (uuid_field.error())
    return std::nullopt;

  std::string_view uuid = uuid_field;
  return std::string(uuid);
}
