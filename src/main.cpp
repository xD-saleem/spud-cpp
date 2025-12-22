#include <fmt/base.h>
#include <fmt/format.h>

#include <iostream>
#include <regex>

#include "simdjson.h"

using namespace simdjson;

int main(void) {
  simdjson::dom::parser parser;
  simdjson::dom::element doc = parser.load("test.json");

  simdjson::dom::array arr = doc.get_array();
  std::cout << arr.size();

  // std::regex uuid_regex(
  //     "^[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}$",
  //     std::regex::icase);
  //
  // for (auto field : doc.get_object()) {
  //   if (field.value.is_string()) {
  //     std::string_view val = field.value;
  //     std::cout << field.value << std::endl;
  //     // if (std::regex_match(val.begin(), val.end(), uuid_regex)) {
  //     // std::cout << "Match found: " << val << " at key: " << field.key
  //     // << std::endl;
  //   }
  // }
}
