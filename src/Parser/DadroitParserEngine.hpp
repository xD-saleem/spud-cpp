#ifndef DADROIT_PARSER_ENGINE_HPP
#define DADROIT_PARSER_ENGINE_HPP

#include <cstdint>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

// Compact structure to track the exact bounding box coordinates of depth-1
// objects
struct JsonSliceBounds {
  uint64_t
      start_offset;    // Absolute byte address position in the mmap file buffer
  uint64_t end_offset; // Ending brace absolute byte position
};

class DadroitParserEngine {
public:
  DadroitParserEngine() = default;
  ~DadroitParserEngine();

  std::vector<JsonSliceBounds> m_index;

  std::mutex m_engineMutex;
  // Core lifecycle methods
  bool loadFile(const std::string &filePath);
  void closeFile();

  // Accessors for your QML handler
  size_t getObjectCount() const;
  std::string_view getJsonSlice(size_t index) const;

  // Debug helper
  uint64_t getFileSize() const { return m_fileSize; }

private:
  // This is the ultra-fast indexing pass loop
  void createIndexAndParse();

  std::string m_filePath;
  uint64_t m_fileSize = 0;
  const char *m_data =
      nullptr; // Points directly to the virtual OS mmap memory buffer

  // Master flat lookup array. Takes up almost no physical RAM.
};

#endif // DADROIT_PARSER_ENGINE_HPP
