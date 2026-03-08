#include "JsonService.hpp"

#include <cctype>

#include "simdjson.h"
using namespace simdjson;

JsonService::JsonService() {}

size_t JsonService::count_total_size(const std::string filename) {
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
