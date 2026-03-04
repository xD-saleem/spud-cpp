#include <fcntl.h>
#include <fmt/base.h>
#include <fmt/format.h>
#include <simdjson.h>
#include <sys/mman.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <vector>

using namespace simdjson;

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <fstream>
#include <iostream>
#include <vector>

struct Result {
  size_t count = 0;
  int depth = 0;
  bool in_string = false;
  bool escape = false;
};

Result process_chunk(const char *data, size_t start, size_t end) {
  Result r;

  for (size_t i = start; i < end; ++i) {
    char c = data[i];

    if (r.in_string) {
      if (r.escape)
        r.escape = false;
      else if (c == '\\')
        r.escape = true;
      else if (c == '"')
        r.in_string = false;
      continue;
    }

    if (c == '"') {
      r.in_string = true;
      continue;
    }

    if (c == '[' || c == '{')
      r.depth++;
    else if (c == ']' || c == '}')
      r.depth--;

    if (c == ',' && r.depth == 1)
      r.count++;
  }

  return r;
}

// int main() {
//   int fd = open("test.json", O_RDONLY);
//   if (fd == -1) {
//     std::cerr << "Cannot open file\n";
//     return 1;
//   }
//
//   struct stat sb;
//   fstat(fd, &sb);
//   size_t filesize = sb.st_size;
//
//   char *data = (char *)mmap(nullptr, filesize, PROT_READ, MAP_PRIVATE, fd,
//   0); if (data == MAP_FAILED) {
//     std::cerr << "mmap failed\n";
//     return 1;
//   }
//
//   size_t num_threads = std::thread::hardware_concurrency();
//   size_t chunk = filesize / num_threads;
//
//   std::vector<std::future<Result>> futures;
//
//   for (size_t t = 0; t < num_threads; ++t) {
//     size_t start = t * chunk;
//     size_t end = (t == num_threads - 1) ? filesize : start + chunk;
//
//     futures.push_back(
//         std::async(std::launch::async, process_chunk, data, start, end));
//   }
//
//   size_t total = 0;
//   for (auto &f : futures)
//     total += f.get().count;
//
//   std::cout << "Top-level array elements: " << total + 1 << "\n";
//
//   munmap(data, filesize);
//   close(fd);
// }
// #include <fstream>
// #include <iostream>
// #include <vector>
//
// int main() {
//   std::ifstream file("test.json", std::ios::binary);
//   if (!file) {
//     std::cerr << "Cannot open file\n";
//     return 1;
//   }
//
//   const size_t BUF_SIZE = 8 * 1024 * 1024; // 8MB
//   std::vector<char> buffer(BUF_SIZE);
//
//   size_t count = 0;
//   int depth = 0;
//   bool in_string = false;
//   bool escape = false;
//   bool seen_value = false;
//
//   while (file.read(buffer.data(), BUF_SIZE) || file.gcount()) {
//     size_t n = file.gcount();
//
//     for (size_t i = 0; i < n; ++i) {
//       char c = buffer[i];
//
//       if (in_string) {
//         escape = (!escape && c == '\\');
//         if (!escape && c == '"')
//           in_string = false;
//         continue;
//       }
//
//       if (c == '"') {
//         in_string = true;
//         continue;
//       }
//
//       if (c == '[' || c == '{')
//         depth++;
//       else if (c == ']' || c == '}')
//         depth--;
//
//       if (depth == 1) {
//         if (c == ',')
//           count++;
//         else if (!seen_value && c != '[' && c != ' ' && c != '\n' &&
//                  c != '\r' && c != '\t') {
//           seen_value = true;
//           count = 1;
//         }
//       }
//     }
//   }
//
//   std::cout << "Top-level array elements: " << count << "\n";
// }
//
// #include <iostream>
//
// #include "simdjson.h"
//
// int main() {
//   simdjson::ondemand::parser parser;
//
//   simdjson::padded_string json = simdjson::padded_string::load("test.json");
//
//   auto doc = parser.iterate(json);
//
//   auto array = doc.get_array();
//
//   size_t count = array.count_elements();
//
//   std::cout << "Top-level array elements: " << count << "\n";
// }
#include <immintrin.h> // AVX2

#include <fstream>
#include <iostream>
#include <vector>

int main() {
  // Open file
  std::ifstream file("test.json", std::ios::binary | std::ios::ate);
  if (!file) {
    std::cerr << "Cannot open file\n";
    return 1;
  }

  size_t filesize = file.tellg();
  file.seekg(0);

  // Read entire file
  std::vector<char> buffer(filesize);
  file.read(buffer.data(), filesize);

  const char *data = buffer.data();
  size_t n = filesize;

  size_t count = 0;
  int depth = 0;
  bool in_string = false;
  bool escape = false;
  bool seen_value = false;

  size_t i = 0;

  // Process 32 bytes at a time
  while (i + 32 <= n) {
    __m256i chunk = _mm256_loadu_si256((__m256i *)(data + i));

    for (int j = 0; j < 32; ++j) {
      char c = ((char *)&chunk)[j];

      // String handling
      if (in_string) {
        escape = (!escape && c == '\\');
        if (!escape && c == '"')
          in_string = false;
        continue;
      }

      if (c == '"') {
        in_string = true;
        continue;
      }

      // Track depth
      if (c == '[' || c == '{')
        depth++;
      else if (c == ']' || c == '}')
        depth--;

      // Count commas at top array level
      if (depth == 1) {
        if (c == ',')
          count++;
        else if (!seen_value && c != '[' && c != ' ' && c != '\n' &&
                 c != '\r' && c != '\t') {
          seen_value = true;
          count = 1; // first element
        }
      }
    }

    i += 32;
  }

  // Process remaining bytes
  for (; i < n; ++i) {
    char c = data[i];

    if (in_string) {
      escape = (!escape && c == '\\');
      if (!escape && c == '"')
        in_string = false;
      continue;
    }

    if (c == '"') {
      in_string = true;
      continue;
    }

    if (c == '[' || c == '{')
      depth++;
    else if (c == ']' || c == '}')
      depth--;

    if (depth == 1) {
      if (c == ',')
        count++;
      else if (!seen_value && c != '[' && c != ' ' && c != '\n' && c != '\r' &&
               c != '\t') {
        seen_value = true;
        count = 1;
      }
    }
  }

  std::cout << "Top-level array elements: " << count << "\n";
}
