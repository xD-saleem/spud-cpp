#include <fmt/base.h>
#include <fmt/format.h>

#include <iostream>

#include "simdjson.h"
using namespace simdjson;
int main(void) {
  ondemand::parser parser;

  padded_string json = padded_string::load("test.json");
  std::cout << json.size() << std::endl;
}
