#include <fstream>
#include <iostream>
#include <stack>
#include <vector>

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
  size_t n = filesize;

  size_t element_count = 0;
  int depth = 0;
  bool in_string = false;
  bool escape = false;
  bool value_started = false;

  for (size_t i = 0; i < n; ++i) {
    char c = data[i];

    // Handle string
    if (in_string) {
      if (!escape && c == '\\')
        escape = true;
      else {
        if (!escape && c == '"')
          in_string = false;
        escape = false;
      }
      continue;
    } else if (c == '"') {
      in_string = true;
      value_started = true; // A string counts as a value
      continue;
    }

    // Track nesting
    if (c == '[' || c == '{') {
      depth++;
      if (depth == 2)
        value_started = false; // new nested element
    } else if (c == ']' || c == '}') {
      if (depth == 1 && value_started) {
        element_count++;
        value_started = false;
      }
      depth--;
    }

    // Only count top-level array elements
    if (depth == 1) {
      if (c == ',') {
        if (value_started) {
          element_count++;
          value_started = false;
        }
      } else if (c != ' ' && c != '\n' && c != '\r' && c != '\t') {
        value_started = true;
      }
    }
  }

  std::cout << "Top-level array elements: " << element_count << "\n";
}
