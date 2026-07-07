
#include "Parser/JsonParserEngine.hpp"

#include <gtest/gtest.h>

#include <vector>

TEST(JsonParserEngine, emptyObject) {
  JsonParserEngine service{};

  service.loadFile("src/Parser/testdata/emptyObj.json");
  auto items = service.discoverRoots();

  EXPECT_EQ(items.size(), 0);

  service.closeFile();
}

TEST(JsonParserEngine, emptyArray) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/emptyArray.json");

  auto items = service.discoverRoots();
  EXPECT_EQ(items.size(), 0);

  service.closeFile();
}

TEST(JsonParserEngine, array) {
  JsonParserEngine service{};

  service.loadFile("src/Parser/testdata/array.json");
  auto items = service.discoverRoots();

  EXPECT_EQ(items.size(), 3);

  service.closeFile();
}

TEST(JsonParserEngine, deepNest) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/deepNest.json");

  auto items = service.discoverRoots();
  EXPECT_EQ(items.size(), 2);

  service.closeFile();
}

TEST(JsonParserEngine, escapedQuotes) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/escapedQuotes.json");

  auto items = service.discoverRoots();
  EXPECT_EQ(items.size(), 2);

  service.closeFile();
}

TEST(JsonParserEngine, largeMixedArray) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/largeMixedArray.json");

  auto items = service.discoverRoots();

  // TODO fix this to become 6
  EXPECT_EQ(items.size(), 3);

  service.closeFile();
}

TEST(JsonParserEngine, nested) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/nested.json");

  auto items = service.discoverRoots();
  EXPECT_EQ(items.size(), 2);

  service.closeFile();
}

TEST(JsonParserEngine, stringsWithComma) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/stringsWithComma.json");

  auto items = service.discoverRoots();
  EXPECT_EQ(items.size(), 3);

  service.closeFile();
}

TEST(JsonParserEngine, veryNested) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/veryNested.json");

  auto items = service.discoverRoots();
  EXPECT_EQ(items.size(), 1);

  items = service.expandNode(items[0]);

  EXPECT_EQ(items[0].type, JsonNode::Type::Array);
  EXPECT_EQ(items[1].type, JsonNode::Type::Object);

  EXPECT_EQ(items[0].keyStart, 5);

  EXPECT_EQ(items[0].keyEnd, 3);

  // for (size_t i = 0; i < items.size(); ++i) {
  //   const auto &node = items[i];
  //
  //   std::cout << "Node " << i << '\n';
  //   std::cout << "  start      : " << node.start << '\n';
  //   std::cout << "  end        : " << node.end << '\n';
  //   std::cout << "  keyStart   : " << node.keyStart << '\n';
  //   std::cout << "  keyEnd     : " << node.keyEnd << '\n';
  //   std::cout << "  depth      : " << node.depth << '\n';
  //   std::cout << "  arrayIndex : " << node.arrayIndex << '\n';
  //
  //   std::cout << "  type       : ";
  //   switch (node.type) {
  //   case JsonNode::Type::Object:
  //     std::cout << "Object";
  //     break;
  //   case JsonNode::Type::Array:
  //     std::cout << "Array";
  //     break;
  //   case JsonNode::Type::Value:
  //     std::cout << "Value";
  //     break;
  //   }
  //   std::cout << "\n\n";
  // }

  service.closeFile();
}
