#include "JsonParserEngine.hpp"

#include <iostream>

// Platform-specific Unix/Linux mmap system headers
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

JsonParserEngine::~JsonParserEngine() { closeFile(); }

bool JsonParserEngine::loadFile(const std::string &filePath) {
  closeFile(); // Safety clear if another file was already open
  m_filePath = filePath;

  // 1. Open the file via file descriptor
  int fd = open(m_filePath.c_str(), O_RDONLY);
  if (fd < 0) {
    std::cerr << "JsonEngine Error: Failed to open file: " << m_filePath
              << "\n";
    return false;
  }

  // 2. Fetch accurate stat size information
  struct stat st;
  if (fstat(fd, &st) < 0) {
    close(fd);
    std::cerr << "JsonEngine Error: fstat failed\n";
    return false;
  }
  m_fileSize = st.st_size;

  if (m_fileSize == 0) {
    close(fd);
    std::cerr << "JsonEngine Error: File is empty\n";
    return false;
  }

  // 3. Establish the Virtual Memory Map layout (Zero physical RAM used
  // initially)
  void *mapped = mmap(NULL, m_fileSize, PROT_READ, MAP_PRIVATE, fd, 0);
  close(fd); // descriptor can safely be closed after mmap succeeds

  if (mapped == MAP_FAILED) {
    std::cerr << "JsonEngine Error: mmap allocation failed\n";
    return false;
  }

  m_data = static_cast<const char *>(mapped);
  return true;
}

void JsonParserEngine::closeFile() {
  if (m_data != nullptr && m_fileSize > 0) {
    munmap(const_cast<char *>(m_data), m_fileSize);
  }
  m_data = nullptr;
  m_fileSize = 0;
  m_index.clear();
}

enum class JsonType { Object, Array, Primitive };

struct IndexNode {
  uint64_t start_offset;
  uint64_t end_offset;
  std::string_view key_name; // Empty if it's an array element
  JsonType type;
  std::vector<size_t> child_indices; // References to children in a flat pool
};

void JsonParserEngine::createIndexAndParse() {
  m_index.clear();
  m_index.reserve(1 << 16);

  bool in_string = false;
  bool escape = false;
  int depth = 0;
  uint64_t current_start = 0;

  for (uint64_t i = 0; i < m_fileSize; ++i) {
    char c = m_data[i];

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

    if (c == '[') {
      depth++;
    } else if (c == ']') {
      depth--;
    } else if (c == '{') {
      if (depth == 1) {
        current_start = i;
      }
      depth++;
    } else if (c == '}') {
      depth--;
      if (depth == 1) {
        m_index.push_back({current_start, i});
      }
    }
  }
}

std::vector<DiscoveredChild>
JsonParserEngine::createIndexAndParse(std::string_view jsonSlice) {
  std::vector<DiscoveredChild> children;
  if (jsonSlice.empty())
    return children;

  children.reserve(32);

  bool in_string = false;
  bool escape = false;
  int depth = 0;

  std::string_view last_key = "";
  size_t val_start = 0;
  bool processing_key = false;

  char root_token = jsonSlice[0];
  char closing_token = (root_token == '{') ? '}' : ']';

  for (size_t i = 0; i < jsonSlice.size(); ++i) {
    char c = jsonSlice[i];

    if (in_string) {
      if (escape) {
        escape = false;
      } else if (c == '\\') {
        escape = true;
      } else if (c == '"') {
        in_string = false;
        if (depth == 1 && root_token == '{' && processing_key) {
          last_key = jsonSlice.substr(val_start + 1, i - val_start - 1);
          processing_key = false;
        }
      }
      continue;
    }

    if (c == '"') {
      in_string = true;
      if (depth == 1 && val_start == 0) {
        val_start = i;
        if (root_token == '{' && last_key.empty()) {
          processing_key = true;
        }
      }
      continue;
    }

    if (c == '{' || c == '[') {
      if (depth == 1 && val_start == 0) {
        val_start = i;
      }
      depth++;
    } else if (c == '}' || c == ']') {
      depth--;
      if (depth == 1 && val_start != 0 && i != (jsonSlice.size() - 1)) {
        std::string_view val_view =
            jsonSlice.substr(val_start, (i - val_start) + 1);
        OnTheFlyType type = (jsonSlice[val_start] == '[')
                                ? OnTheFlyType::Array
                                : OnTheFlyType::Object;

        children.push_back({last_key, val_view, type});

        val_start = 0;
        last_key = "";
      }
    } else if (c == ':') {
      if (depth == 1 && root_token == '{') {
        size_t look_ahead = i + 1;
        while (look_ahead < jsonSlice.size() &&
               (jsonSlice[look_ahead] == ' ' || jsonSlice[look_ahead] == '\t' ||
                jsonSlice[look_ahead] == '\n' ||
                jsonSlice[look_ahead] == '\r')) {
          look_ahead++;
        }

        if (jsonSlice[look_ahead] != '{' && jsonSlice[look_ahead] != '[' &&
            jsonSlice[look_ahead] != '"') {
          val_start = look_ahead;
        }
      }
    } else if (c == ',' || c == closing_token) {
      if (depth == 1 && val_start != 0) {
        size_t val_end = i;
        while (val_end > val_start && (jsonSlice[val_end - 1] == ' ' ||
                                       jsonSlice[val_end - 1] == '\t' ||
                                       jsonSlice[val_end - 1] == '\n' ||
                                       jsonSlice[val_end - 1] == '\r' ||
                                       jsonSlice[val_end - 1] == ',')) {
          val_end--;
        }

        std::string_view val_view =
            jsonSlice.substr(val_start, val_end - val_start);
        children.push_back({last_key, val_view, OnTheFlyType::Value});

        val_start = 0;
        last_key = "";
      }
    }
  }
  return children;
}

size_t JsonParserEngine::getObjectCount() const { return m_index.size(); }

std::string_view JsonParserEngine::getJsonSlice(size_t index) const {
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

std::vector<uint64_t>
JsonParserEngine::find_keyword_offsets(std::string keyword) {
  std::vector<uint64_t> vec;

  std::cout << keyword << "\n";
  // auto count = 0;
  // for (auto i = 0; i < m_index.size(); ++i) {
  //   uint64_t offset = m_index[i];
  //   std::string_view json_view = get_json_at(offset);
  //
  //   if (json_view.contains(keyword)) {
  //     vec.push_back(offset);
  //   }
  // }
  return vec;
}
