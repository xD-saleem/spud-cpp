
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

// TODO iterate through veryNested and make sure all fields are asserted
TEST(JsonParserEngine, veryNested) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/veryNested.json");

  auto items = service.discoverRoots();
  EXPECT_EQ(items.size(), 1);

  items = service.expandNode(items[0]);

  EXPECT_EQ(items[0].type, JsonNode::Type::Array);
  EXPECT_EQ(items[1].type, JsonNode::Type::Object);

  service.closeFile();
}
