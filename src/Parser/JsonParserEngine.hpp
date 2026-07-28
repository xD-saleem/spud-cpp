#ifndef JSON_PARSER_ENGINE_HPP
#define JSON_PARSER_ENGINE_HPP

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "Channel/Channel.hpp"

struct JsonNode {
  uint32_t start; // First byte of the value
  uint32_t end;   // Last byte of the value

  uint32_t keyStart; // First character of key
  uint32_t keyEnd;   // Last character of key

  uint16_t depth;
  int32_t arrayIndex = -1;

  enum class Type : uint8_t { Object, Array, Value } type;
};

struct SearchHit {
  JsonNode node;
  uint32_t matchStart;
  uint32_t matchEnd;
};

class JsonParserEngine {
public:
  JsonParserEngine() = default;
  ~JsonParserEngine();

  const char *m_data = nullptr;

  // Methods
  bool loadFile(const std::string &filePath);
  void closeFile();
  uint64_t getFileSize() const;
  std::vector<JsonNode> discoverRoots();

  std::string_view key(const JsonNode &node) const;
  std::string_view value(const JsonNode &node) const;

  std::vector<JsonNode> discoverChildren(uint32_t begin, uint32_t end,
                                         uint16_t childDepth) const;

  std::vector<JsonNode> expandNode(const JsonNode &parent) const;

  void findKeywords(const std::string_view keyword,
                    std::shared_ptr<Channel<SearchHit>> &channel) const;

  void setCaseInsensitive(const bool caseInsensitive);

  void setRegex(const bool regex);

  JsonNode nodeAroundOffset(uint32_t offset) const;
  // TODO put this in c++
  const char *data() const noexcept { return m_data; }

private:
  bool isCaseInsensitive = false;
  bool isRegexToggled = false;
  uint64_t m_fileSize = 0;
  std::string m_filePath;

  int m_fd = -1;
};

#endif // JSON_PARSER_ENGINE_HPP
