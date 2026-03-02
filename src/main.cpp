#include <fcntl.h>
#include <fmt/base.h>
#include <fmt/format.h>
#include <simdjson.h>
#include <sys/mman.h>
#include <unistd.h>

#include <atomic>
#include <cstring>
#include <iostream>
#include <thread>
#include <vector>

using namespace simdjson;

#include <fstream>
#include <iostream>
#include <vector>

int main() {
  std::ifstream file("test.json", std::ios::binary);
  if (!file) {
    std::cerr << "Cannot open file\n";
    return 1;
  }

  const size_t BUF_SIZE = 8 * 1024 * 1024; // 8MB
  std::vector<char> buffer(BUF_SIZE);

  size_t count = 0;
  int depth = 0;
  bool in_string = false;
  bool escape = false;
  bool first_element_found = false;

  while (file.read(buffer.data(), BUF_SIZE) || file.gcount()) {
    size_t n = file.gcount();
    for (size_t i = 0; i < n; ++i) {
      char c = buffer[i];

      // handle strings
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

      // track depth
      if (c == '[' || c == '{')
        depth++;
      else if (c == ']' || c == '}')
        depth--;

      // count commas at top array level
      if (c == ',' && depth == 1) {
        count++;
      }

      // detect first element
      if (!first_element_found && depth == 1 && c != '[' && c != ' ' &&
          c != '\n' && c != '\r' && c != '\t') {
        first_element_found = true;
        count = 1;
      }
    }
  }

  std::cout << "Top-level array elements: " << count << "\n";
}
