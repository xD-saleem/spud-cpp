#include "JsonParserEngine.hpp"

#include <fcntl.h>
#include <qdebug.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <iostream>
#include <string_view>

JsonParserEngine::~JsonParserEngine() { closeFile(); }

bool JsonParserEngine::loadFile(const std::string &filePath) {
  closeFile();

  m_filePath = filePath;

  m_fd = open(m_filePath.c_str(), O_RDONLY);
  if (m_fd == -1) {
    std::cerr << "JsonEngine: Failed to open file: " << m_filePath << '\n';
    return false;
  }

  struct stat st{};
  if (fstat(m_fd, &st) == -1) {
    std::cerr << "JsonEngine: fstat failed\n";
    close(m_fd);
    m_fd = -1;
    return false;
  }

  if (st.st_size == 0) {
    std::cerr << "JsonEngine: File is empty\n";
    close(m_fd);
    m_fd = -1;
    return false;
  }

  m_fileSize = static_cast<uint64_t>(st.st_size);

  void *mapped = mmap(nullptr, m_fileSize, PROT_READ, MAP_PRIVATE, m_fd, 0);

  if (mapped == MAP_FAILED) {
    std::cerr << "JsonEngine: mmap failed\n";
    close(m_fd);
    m_fd = -1;
    m_fileSize = 0;
    return false;
  }

  // The mapping survives after close(), so we don't need to keep the fd open.
  close(m_fd);
  m_fd = -1;

  m_data = static_cast<const char *>(mapped);

  return true;
}

static std::string jsonPathProperty(const std::string &parent,
                                    std::string_view key) {
  // Simple form. For keys containing punctuation, use bracket notation.
  bool simple = !key.empty();

  for (char c : key) {
    if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '_' ||
          c == '$')) {
      simple = false;
      break;
    }
  }

  if (simple)
    return parent + "." + std::string(key);

  return parent + "['" + std::string(key) + "']";
}

static std::string jsonPathIndex(const std::string &parent, int32_t index) {
  return parent + "[" + std::to_string(index) + "]";
}
void JsonParserEngine::closeFile() {
  if (m_data != nullptr) {
    munmap(const_cast<char *>(m_data), m_fileSize);
    m_data = nullptr;
  }

  if (m_fd != -1) {
    close(m_fd);
    m_fd = -1;
  }

  m_fileSize = 0;
  m_filePath.clear();
}

uint64_t JsonParserEngine::getFileSize() const { return m_fileSize; }

std::vector<JsonNode> JsonParserEngine::discoverRoots() {
  if (!m_data || m_fileSize == 0)
    return {};

  return discoverChildren(0, static_cast<uint32_t>(m_fileSize - 1), 0, "$");
}

std::vector<JsonNode>
JsonParserEngine::expandNode(const JsonNode &parent) const {
  std::cout << "PATH: " << parent.path << "\n";

  if (parent.type == JsonNode::Type::Value)
    return {};

  return discoverChildren(parent.start, parent.end, parent.depth + 1,
                          parent.path);
}

std::vector<JsonNode>
JsonParserEngine::discoverChildren(uint32_t begin, uint32_t end,
                                   uint16_t childDepth,
                                   const std::string &parentPath) const {
  std::vector<JsonNode> out;

  if (!m_data || begin >= end)
    return out;

  char root = m_data[begin];

  if (root != '{' && root != '[')
    return out;

  const bool parentIsObject = (root == '{');
  const bool parentIsArray = (root == '[');

  int32_t arrayIndex = 0;

  bool inString = false;
  bool escape = false;

  int depth = 0;

  uint32_t keyStart = 0;
  uint32_t keyEnd = 0;

  uint32_t valueStart = 0;
  bool haveValueStart = false;

  for (uint32_t i = begin; i <= end; ++i) {
    char c = m_data[i];

    if (inString) {
      if (escape) {
        escape = false;
      } else if (c == '\\') {
        escape = true;
      } else if (c == '"') {
        inString = false;

        if (parentIsObject && depth == 1 && keyEnd == 0)
          keyEnd = i - 1;
      }

      continue;
    }

    if (c == '"') {
      inString = true;

      if (parentIsObject && depth == 1 && !haveValueStart) {
        keyStart = i + 1;
        keyEnd = 0;
      } else if (!parentIsObject && depth == 1 && !haveValueStart) {
        valueStart = i;
        haveValueStart = true;
      }

      continue;
    }

    if (c == ':') {
      if (parentIsObject && depth == 1) {
        uint32_t j = i + 1;

        while (j <= end && (m_data[j] == ' ' || m_data[j] == '\n' ||
                            m_data[j] == '\r' || m_data[j] == '\t')) {
          ++j;
        }

        valueStart = j;
        haveValueStart = true;
      }

      continue;
    }

    if (c == '{' || c == '[') {
      if (!haveValueStart && depth == 1) {
        valueStart = i;
        haveValueStart = true;
      }

      ++depth;
      continue;
    }

    if (c == '}' || c == ']') {
      // Closing a nested object/array.
      if (haveValueStart &&
          (m_data[valueStart] == '{' || m_data[valueStart] == '[') &&
          depth == 2) {
        JsonNode node;
        node.start = valueStart;
        node.end = i;
        node.keyStart = parentIsObject ? keyStart : 0;
        node.keyEnd = parentIsObject ? keyEnd : 0;
        node.depth = childDepth;
        node.arrayIndex = parentIsArray ? arrayIndex++ : -1;
        node.type = (m_data[valueStart] == '{') ? JsonNode::Type::Object
                                                : JsonNode::Type::Array;
        if (parentIsObject) {
          std::string_view key(m_data + keyStart,
                               keyEnd >= keyStart ? keyEnd - keyStart + 1 : 0);

          node.path = jsonPathProperty(parentPath, key);
        } else {
          node.path = jsonPathIndex(parentPath, node.arrayIndex);
        }

        out.push_back(std::move(node));

        haveValueStart = false;
        keyStart = keyEnd = 0;
      }

      --depth;

      // Last primitive value before closing ] or }
      if (depth == 0 && haveValueStart && m_data[valueStart] != '{' &&
          m_data[valueStart] != '[') {
        uint32_t valueEnd = i - 1;

        while (valueEnd > valueStart &&
               (m_data[valueEnd] == ' ' || m_data[valueEnd] == '\n' ||
                m_data[valueEnd] == '\r' || m_data[valueEnd] == '\t')) {
          --valueEnd;
        }

        JsonNode node;
        node.start = valueStart;
        node.end = valueEnd;
        node.keyStart = parentIsObject ? keyStart : 0;
        node.keyEnd = parentIsObject ? keyEnd : 0;
        node.depth = childDepth;
        node.arrayIndex = parentIsArray ? arrayIndex++ : -1;
        node.type = JsonNode::Type::Value;

        if (parentIsObject) {
          std::string_view key(m_data + keyStart,
                               keyEnd >= keyStart ? keyEnd - keyStart + 1 : 0);

          node.path = jsonPathProperty(parentPath, key);
        } else {
          node.path = jsonPathIndex(parentPath, node.arrayIndex);
        }

        out.push_back(std::move(node));

        haveValueStart = false;
        keyStart = keyEnd = 0;
      }

      continue;
    }

    // Primitive value start (number, true, false, null)
    if (depth == 1 && !haveValueStart &&
        !std::isspace(static_cast<unsigned char>(c)) && c != ',') {
      valueStart = i;
      haveValueStart = true;
    }

    // Primitive value terminated by comma.
    if (c == ',' && depth == 1 && haveValueStart) {
      uint32_t valueEnd = i - 1;

      while (valueEnd > valueStart &&
             (m_data[valueEnd] == ' ' || m_data[valueEnd] == '\n' ||
              m_data[valueEnd] == '\r' || m_data[valueEnd] == '\t')) {
        --valueEnd;
      }

      JsonNode node;
      node.start = valueStart;
      node.end = valueEnd;
      node.keyStart = parentIsObject ? keyStart : 0;
      node.keyEnd = parentIsObject ? keyEnd : 0;
      node.depth = childDepth;
      node.arrayIndex = parentIsArray ? arrayIndex++ : -1;
      node.type = JsonNode::Type::Value;

      if (parentIsObject) {
        std::string_view key(m_data + keyStart,
                             keyEnd >= keyStart ? keyEnd - keyStart + 1 : 0);

        node.path = jsonPathProperty(parentPath, key);
      } else {
        node.path = jsonPathIndex(parentPath, node.arrayIndex);
      }

      out.push_back(std::move(node));

      haveValueStart = false;
      keyStart = keyEnd = 0;
    }
  }

  return out;
}

std::string_view JsonParserEngine::key(const JsonNode &node) const {
  if (!m_data || node.keyEnd < node.keyStart)
    return {};

  return {m_data + node.keyStart,
          static_cast<size_t>(node.keyEnd - node.keyStart + 1)};
}

std::string_view JsonParserEngine::value(const JsonNode &node) const {
  if (!m_data || node.end < node.start)
    return {};

  return {m_data + node.start, static_cast<size_t>(node.end - node.start + 1)};
}

std::vector<SearchHit>
JsonParserEngine::findKeywords(std::string_view keyword) const {
  std::vector<SearchHit> results;

  if (!m_data || keyword.empty())
    return results;

  const char *begin = m_data;
  const char *end = m_data + m_fileSize;
  const char *pos = begin;

  while (pos < end) {
    // TODO add regex:
    if (isCaseInsensitive) {
      pos = std::search(pos, end, keyword.begin(), keyword.end(),
                        [](unsigned char a, unsigned char b) {
                          return std::tolower(a) == std::tolower(b);
                        });
    } else {
      pos = std::search(pos, end, keyword.begin(), keyword.end());
    }

    if (pos == end)
      break;

    const uint32_t hitStart = static_cast<uint32_t>(pos - begin);

    const uint32_t hitEnd =
        hitStart + static_cast<uint32_t>(keyword.size()) - 1;

    SearchHit hit;
    hit.node = nodeAroundOffset(hitStart);
    hit.matchStart = hitStart;
    hit.matchEnd = hitEnd;

    results.push_back(hit);

    pos += keyword.size();
  }

  return results;
}
JsonNode JsonParserEngine::nodeAroundOffset(uint32_t offset) const {
  JsonNode node{};

  uint32_t start = offset;
  while (start > 0 && m_data[start] != ',' && m_data[start] != '{' &&
         m_data[start] != '[') {
    --start;
  }

  if (m_data[start] == ',' || m_data[start] == '{' || m_data[start] == '[')
    ++start;

  while (start < m_fileSize &&
         std::isspace(static_cast<unsigned char>(m_data[start]))) {
    ++start;
  }

  uint32_t end = offset;
  while (end < m_fileSize && m_data[end] != ',' && m_data[end] != '}' &&
         m_data[end] != ']') {
    ++end;
  }

  if (end > start)
    --end;

  while (end > start && std::isspace(static_cast<unsigned char>(m_data[end]))) {
    --end;
  }

  node.start = start;
  node.end = end;
  node.keyStart = 0;
  node.keyEnd = 0;
  node.depth = 0;
  node.arrayIndex = -1;

  if (m_data[start] == '{')
    node.type = JsonNode::Type::Object;
  else if (m_data[start] == '[')
    node.type = JsonNode::Type::Array;
  else
    node.type = JsonNode::Type::Value;

  return node;
}

void JsonParserEngine::setCaseInsensitive(const bool caseInsensitive) {
  isCaseInsensitive = caseInsensitive;
}
