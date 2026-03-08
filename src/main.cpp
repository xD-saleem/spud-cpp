#include <fstream>
#include <iostream>
#include <vector>

#include "simdjson.h"
using namespace simdjson;

#include "JsonService/JsonService.hpp"

int main() {
  const std::string filename = "test.json";
  std::ifstream file("test.json", std::ios::binary | std::ios::ate);
  if (!file) {
    std::cerr << "Cannot open file\n";
    return 1;
  }

  size_t filesize = file.tellg();
  file.seekg(0);

  std::vector<char> buffer(filesize);
  file.read(buffer.data(), filesize);

  const char *data = buffer.data();

  auto json_service = JsonService();
  auto jsonSizeTopLevel = json_service.count_top_level_elements(data, filesize);

  ondemand::parser parser;
  padded_string json = padded_string::load(filename);
  auto jsonSize = json.size();
  //
  // std::cout << "top level" << jsonSizeTopLevel << "\n";
  // std::cout << "jsonSize" << jsonSize << "\n";
}
