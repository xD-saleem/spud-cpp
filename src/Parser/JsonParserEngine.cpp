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
  m_root.clear();
}

// void JsonParserEngine::createIndexAndParse() {
//   m_root.clear();
//   m_root.reserve(1 << 16);
//
//   bool in_string = false;
//   bool escape = false;
//   int depth = 0;
//   uint64_t current_start = 0;
//
//   for (uint64_t i = 0; i < m_fileSize; ++i) {
//     char c = m_data[i];
//
//     if (in_string) {
//       if (escape) {
//         escape = false;
//       } else if (c == '\\') {
//         escape = true;
//       } else if (c == '"') {
//         in_string = false;
//       }
//       continue;
//     } else if (c == '"') {
//       in_string = true;
//       continue;
//     }
//
//     if (c == '[') {
//       depth++;
//     } else if (c == ']') {
//       depth--;
//     } else if (c == '{') {
//       if (depth == 1) {
//         current_start = i;
//       }
//       depth++;
//     } else if (c == '}') {
//       depth--;
//       if (depth == 1) {
//         m_root.push_back({current_start, i});
//       }
//     }
//   }
// }

// std::vector<DiscoveredChild>
// JsonParserEngine::createIndexAndParse(std::string_view jsonSlice) {
//   std::vector<DiscoveredChild> children;
//   if (jsonSlice.empty())
//     return children;
//
//   children.reserve(32);
//
//   bool in_string = false;
//   bool escape = false;
//   int depth = 0;
//
//   std::string_view last_key = "";
//   size_t val_start = 0;
//   bool processing_key = false;
//
//   char root_token = jsonSlice[0];
//   char closing_token = (root_token == '{') ? '}' : ']';
//
//   for (size_t i = 0; i < jsonSlice.size(); ++i) {
//     char c = jsonSlice[i];
//
//     if (in_string) {
//       if (escape) {
//         escape = false;
//       } else if (c == '\\') {
//         escape = true;
//       } else if (c == '"') {
//         in_string = false;
//         if (depth == 1 && root_token == '{' && processing_key) {
//           last_key = jsonSlice.substr(val_start + 1, i - val_start - 1);
//           processing_key = false;
//         }
//       }
//       continue;
//     }
//
//     if (c == '"') {
//       in_string = true;
//       if (depth == 1 && val_start == 0) {
//         val_start = i;
//         if (root_token == '{' && last_key.empty()) {
//           processing_key = true;
//         }
//       }
//       continue;
//     }
//
//     if (c == '{' || c == '[') {
//       if (depth == 1 && val_start == 0) {
//         val_start = i;
//       }
//       depth++;
//     } else if (c == '}' || c == ']') {
//       depth--;
//       if (depth == 1 && val_start != 0 && i != (jsonSlice.size() - 1)) {
//         std::string_view val_view =
//             jsonSlice.substr(val_start, (i - val_start) + 1);
//         OnTheFlyType type = (jsonSlice[val_start] == '[')
//                                 ? OnTheFlyType::Array
//                                 : OnTheFlyType::Object;
//
//         children.push_back({last_key, val_view, type});
//
//         val_start = 0;
//         last_key = "";
//       }
//     } else if (c == ':') {
//       if (depth == 1 && root_token == '{') {
//         size_t look_ahead = i + 1;
//         while (look_ahead < jsonSlice.size() &&
//                (jsonSlice[look_ahead] == ' ' || jsonSlice[look_ahead] == '\t'
//                ||
//                 jsonSlice[look_ahead] == '\n' ||
//                 jsonSlice[look_ahead] == '\r')) {
//           look_ahead++;
//         }
//
//         if (jsonSlice[look_ahead] != '{' && jsonSlice[look_ahead] != '[' &&
//             jsonSlice[look_ahead] != '"') {
//           val_start = look_ahead;
//         }
//       }
//     } else if (c == ',' || c == closing_token) {
//       if (depth == 1 && val_start != 0) {
//         size_t val_end = i;
//         while (val_end > val_start && (jsonSlice[val_end - 1] == ' ' ||
//                                        jsonSlice[val_end - 1] == '\t' ||
//                                        jsonSlice[val_end - 1] == '\n' ||
//                                        jsonSlice[val_end - 1] == '\r' ||
//                                        jsonSlice[val_end - 1] == ',')) {
//           val_end--;
//         }
//
//         std::string_view val_view =
//             jsonSlice.substr(val_start, val_end - val_start);
//         children.push_back({last_key, val_view, OnTheFlyType::Value});
//
//         val_start = 0;
//         last_key = "";
//       }
//     }
//   }
//   return children;
// }

size_t JsonParserEngine::getObjectCount() const { return m_root.size(); }

// std::string_view JsonParserEngine::getJsonSlice(size_t index) const {
//   if (index >= m_root.size() || m_data == nullptr) {
//     return std::string_view(); // Return empty slice on invalid bounds safely
//   }
//
//   uint64_t start = m_root[index].start_offset;
//   uint64_t end = m_root[index].end_offset;
//   uint64_t length = (end - start) + 1;
//
//   // ZERO-COPY extraction: points natively back to fast virtual mmap
//   // buffer
//   return std::string_view(m_data + start, length);
// }

std::vector<uint64_t>
JsonParserEngine::find_keyword_offsets(std::string keyword) {
  std::vector<uint64_t> vec;

  // for (auto i = 0; i < m_root.size(); ++i) {
  //   std::string_view json_view = getJsonSlice(i);
  //   if (json_view.contains(keyword)) {
  //     vec.push_back(i);
  //   }
  // }
  return vec;
}

std::vector<DiscoveredChild>
JsonParserEngine::discoverChildren(std::string_view jsonSlice) {
  std::vector<DiscoveredChild> children;
  if (jsonSlice.empty())
    return children;

  children.reserve(32);

  bool in_string = false;
  bool escape = false;

  int depth = 0;

  std::string_view key;
  size_t key_start = 0;

  size_t val_start = std::string_view::npos;

  char root = jsonSlice[0];
  bool is_array = (root == '[');
  char closing = (is_array ? ']' : '}');

  int arrayIndex = 0;

  for (size_t i = 0; i < jsonSlice.size(); ++i) {
    char c = jsonSlice[i];

    // ---------------- STRING HANDLING ----------------
    if (in_string) {
      if (escape) {
        escape = false;
      } else if (c == '\\') {
        escape = true;
      } else if (c == '"') {
        in_string = false;

        // capture key
        if (depth == 1 && !is_array && key_start != std::string_view::npos) {
          key = jsonSlice.substr(key_start, i - key_start);
          key_start = std::string_view::npos;
        }
      }
      continue;
    }

    if (c == '"') {
      in_string = true;

      if (depth == 1 && !is_array && key_start == std::string_view::npos) {
        key_start = i + 1;
      }

      continue;
    }

    // ---------------- STRUCTURE ----------------
    if (c == '{' || c == '[') {
      if (depth == 1 && val_start == std::string_view::npos) {
        val_start = i;
      }

      depth++;
      continue;
    }

    if (c == '}' || c == ']') {
      depth--;

      // ---------------- EMIT CHILD ----------------
      if (depth == 1 && val_start != std::string_view::npos) {
        size_t end = i + 1;

        std::string_view value = jsonSlice.substr(val_start, end - val_start);

        OnTheFlyType type = (jsonSlice[val_start] == '[')
                                ? OnTheFlyType::Array
                                : OnTheFlyType::Object;

        if (is_array) {
          children.emplace_back(std::string_view{}, value, type, arrayIndex++);
        } else {
          children.push_back(DiscoveredChild{key, value, type, -1});
        }

        val_start = std::string_view::npos;
        key = {};
      }

      continue;
    }

    // ---------------- OBJECT VALUE START ----------------
    if (c == ':') {
      if (depth == 1 && !is_array) {
        size_t j = i + 1;

        while (j < jsonSlice.size() &&
               (jsonSlice[j] == ' ' || jsonSlice[j] == '\n' ||
                jsonSlice[j] == '\t' || jsonSlice[j] == '\r')) {
          j++;
        }

        val_start = j;
      }
      continue;
    }

    // ---------------- VALUE END ----------------
    if ((c == ',' || c == closing) && depth == 1) {
      if (val_start != std::string_view::npos) {
        size_t end = i;

        while (end > val_start &&
               (jsonSlice[end - 1] == ' ' || jsonSlice[end - 1] == '\n' ||
                jsonSlice[end - 1] == '\t' || jsonSlice[end - 1] == '\r' ||
                jsonSlice[end - 1] == ',')) {
          end--;
        }

        std::string_view value = jsonSlice.substr(val_start, end - val_start);

        children.push_back({key, value, OnTheFlyType::Value, -1});

        val_start = std::string_view::npos;
        key = {};
      }
    }
  }

  return children;
}

void JsonParserEngine::setRoot(std::vector<DiscoveredChild> &&root) {
  m_root = std::move(root);
}
