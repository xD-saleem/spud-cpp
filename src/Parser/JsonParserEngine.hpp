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

enum class OnTheFlyType { Object, Array, Value };

struct InitialSlice {
  uint64_t start_offset;
  uint64_t end_offset;
};

struct DiscoveredChild {
  std::string_view key;
  std::string_view value;
  OnTheFlyType type;
  int arrayIndex;
};
enum class JsonType { Object, Array, Primitive };

struct IndexNode {
  uint64_t start_offset;
  uint64_t end_offset;
  std::string_view key_name; // Empty if it's an array element
  JsonType type;
  std::vector<size_t> child_indices; // References to children in a flat pool
  std::string_view displayLabel;
};

class JsonParserEngine {
public:
  JsonParserEngine() = default;
  ~JsonParserEngine();

  std::vector<DiscoveredChild> m_root;

  // Core lifecycle methods
  bool loadFile(const std::string &filePath);
  void closeFile();

  // Accessors for QML handler
  size_t getObjectCount() const;
  std::string_view getJsonSlice(size_t index) const;

  uint64_t getFileSize() const { return m_fileSize; }
  void createIndexAndParse();

  void setRoot(std::vector<DiscoveredChild> &&root);

  std::vector<DiscoveredChild> createIndexAndParse(std::string_view jsonSlice);
  std::vector<uint64_t> find_keyword_offsets(std::string keyword);

  std::vector<DiscoveredChild> discoverChildren(std::string_view jsonSlice);
  uint64_t m_fileSize = 0;

  std::string m_filePath;
  const char *m_data =
      nullptr; // Points directly to the virtual OS mmap memory buffer
               // Master flat lookup array. Takes up almost no physical RAM.

private:
};

#endif // DADROIT_PARSER_ENGINE_HPP
