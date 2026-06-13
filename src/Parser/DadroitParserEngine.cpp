#include "DadroitParserEngine.hpp"

#include <iostream>
#include <stdexcept>

// Platform-specific Unix/Linux mmap system headers
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

DadroitParserEngine::~DadroitParserEngine() { closeFile(); }

bool DadroitParserEngine::loadFile(const std::string &filePath) {
  closeFile(); // Safety clear if another file was already open
  m_filePath = filePath;

  // 1. Open the file via file descriptor
  int fd = open(m_filePath.c_str(), O_RDONLY);
  if (fd < 0) {
    std::cerr << "DadroitEngine Error: Failed to open file: " << m_filePath
              << "\n";
    return false;
  }

  // 2. Fetch accurate stat size information
  struct stat st;
  if (fstat(fd, &st) < 0) {
    close(fd);
    std::cerr << "DadroitEngine Error: fstat failed\n";
    return false;
  }
  m_fileSize = st.st_size;

  if (m_fileSize == 0) {
    close(fd);
    std::cerr << "DadroitEngine Error: File is empty\n";
    return false;
  }

  // 3. Establish the Virtual Memory Map layout (Zero physical RAM used
  // initially)
  void *mapped = mmap(NULL, m_fileSize, PROT_READ, MAP_PRIVATE, fd, 0);
  close(fd); // descriptor can safely be closed after mmap succeeds

  if (mapped == MAP_FAILED) {
    std::cerr << "DadroitEngine Error: mmap allocation failed\n";
    return false;
  }

  m_data = static_cast<const char *>(mapped);

  // 4. Trigger the high-speed indexer scan pass
  createIndexAndParse();
  return true;
}

void DadroitParserEngine::closeFile() {
  if (m_data != nullptr && m_fileSize > 0) {
    munmap(const_cast<char *>(m_data), m_fileSize);
  }
  m_data = nullptr;
  m_fileSize = 0;
  m_index.clear();
}

void DadroitParserEngine::createIndexAndParse() {
  m_index.clear();
  m_index.reserve(
      1 << 16); // Pre-allocate initial boundary tracker sizing (65k slots)

  bool in_string = false;
  bool escape = false;
  int depth = 0;
  uint64_t current_start = 0;

  // Fast linear memory page streaming pass loop
  for (uint64_t i = 0; i < m_fileSize; ++i) {
    char c = m_data[i];

    // --- Allocation-Free String Tracking Boundary ---
    if (in_string) {
      if (escape) {
        escape = false;
      } else if (c == '\\') {
        escape = true;
      } else if (c == '"') {
        in_string = false;
      }
      continue;
    } else if (c == '"') {
      in_string = true;
      continue;
    }

    // --- Dadroit Structural 1-Depth Coordinated Scope Matching ---
    if (c == '[') {
      depth++;
    } else if (c == ']') {
      depth--;
    } else if (c == '{') {
      if (depth == 1) {
        current_start =
            i; // Save exact byte offset where depth-1 object started
      }
      depth++;
    } else if (c == '}') {
      depth--;
      if (depth == 1) {
        // Found matching depth-1 closing boundary. Commit to memory table
        // instantly.
        m_index.push_back({current_start, i});
      }
    }
  }
}

size_t DadroitParserEngine::getObjectCount() const { return m_index.size(); }

std::string_view DadroitParserEngine::getJsonSlice(size_t index) const {
  if (index >= m_index.size() || m_data == nullptr) {
    return std::string_view(); // Return empty slice on invalid bounds safely
  }

  uint64_t start = m_index[index].start_offset;
  uint64_t end = m_index[index].end_offset;
  uint64_t length = (end - start) + 1;

  // ZERO-COPY extraction: points natively back into your fast virtual mmap
  // buffer
  return std::string_view(m_data + start, length);
}
