#include "JsonService.hpp"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cctype>
#include <ostream>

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

std::vector<simdjson::padded_string_view>
JsonService::create_index_and_parse() {
  int fd = open(filename.c_str(), O_RDONLY);
  struct stat st;
  fstat(fd, &st);
  size_t file_size = st.st_size;

  // 1.simdjson needs padding at the end of the buffer
  size_t total_size = file_size + simdjson::SIMDJSON_PADDING;
  void *mapped = mmap(NULL, total_size, PROT_READ, MAP_PRIVATE, fd, 0);
  close(fd);

  // 2. Create a view to make simpjson parser understands
  simdjson::padded_string_view json_view((const char *)mapped, file_size,
                                         total_size);

  // 3. Parse and Index
  doc = parser.iterate(json_view);
  // std::vector<std::string_view> index;

  std::vector<simdjson::padded_string_view> index;

  switch (doc.type()) {
  case ondemand::json_type::array: {
    ondemand::array arr = doc.get_array();
    for (auto value : arr) {
      simdjson::padded_string_view raw;
      value.raw_json().get(raw);
      index.emplace_back(raw);
    }
    break;
  }
  case ondemand::json_type::object: {
    ondemand::object obj = doc.get_object();
    // index.emplace_back(obj.raw_jso);
    break;
  }
  default:
    // TODO use std::optional
    throw std::runtime_error("Unexpected JSON type at top level");
  }

  std::cout << "SALEEM" << index[0] << "\n";
  return index;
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
