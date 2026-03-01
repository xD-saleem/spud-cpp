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

size_t THREADS = std::thread::hardware_concurrency();

struct Chunk {
  const char *data;
  size_t size;
};

size_t count_commas_top_level(const Chunk &chunk) {
  size_t count = 0;
  int depth = 0;
  bool in_string = false;
  bool escape = false;

  for (size_t i = 0; i < chunk.size; ++i) {
    char c = chunk.data[i];

    if (in_string) {
      if (escape) {
        escape = false;
        continue;
      }
      if (c == '\\') {
        escape = true;
        continue;
      }
      if (c == '"')
        in_string = false;
      continue;
    }

    if (c == '"') {
      in_string = true;
      continue;
    }

    if (c == '[')
      depth++;
    else if (c == ']')
      depth--;
    else if (c == ',' && depth == 1) {
      count++;
    }
  }
  return count;
}

int main() {
  int fd = open("test.json", O_RDONLY);
  size_t size = lseek(fd, 0, SEEK_END);

  void *map = mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fd, 0);
  close(fd);

  const char *data = static_cast<const char *>(map);

  size_t chunk_size = size / THREADS;
  std::vector<std::thread> workers;
  std::atomic<size_t> comma_count{0};

  for (size_t i = 0; i < THREADS; ++i) {
    size_t start = i * chunk_size;
    size_t end = (i == THREADS - 1) ? size : (i + 1) * chunk_size;

    workers.emplace_back([&, start, end]() {
      Chunk c{data + start, end - start};
      size_t local = count_commas_top_level(c);
      comma_count.fetch_add(local, std::memory_order_relaxed);
    });
  }

  for (auto &t : workers)
    t.join();

  // +1 for last element
  size_t total_elements = comma_count + 1;

  std::cout << "Total elements: " << total_elements << "\n";

  munmap(map, size);
}
