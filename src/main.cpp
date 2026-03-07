#include <fstream>
#include <iostream>
#include <vector>

#include "JsonService/JsonService.hpp"

int main() {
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
  json_service.count_top_level_elements(data, filesize);
}
