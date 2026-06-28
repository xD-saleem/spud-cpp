
#include "Parser/JsonParserEngine.hpp"

#include <gtest/gtest.h>

#include <vector>

TEST(JsonParserEngine, emptyObject) {
  JsonParserEngine service{};

  service.loadFile("src/Parser/testdata/emptyObj.json");
  service.createIndexAndParse();
  service.closeFile();

  EXPECT_EQ(service.m_index.size(), 0);
}

TEST(JsonParserEngine, emptyArray) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/emptyArray.json");
  service.createIndexAndParse();
  service.closeFile();
  EXPECT_EQ(service.m_index.size(), 0);
}

TEST(JsonParserEngine, array) {
  JsonParserEngine service{};

  service.loadFile("src/Parser/testdata/array.json");
  service.createIndexAndParse();
  service.closeFile();

  EXPECT_EQ(service.m_index.size(), 3);
}

// TEST(JsonParserEngine, deepNest) {
//   JsonParserEngine service{};
//   service.loadFile("src/Parser/testdata/deepNest.json");
//   service.createIndexAndParse();
//   service.closeFile();
//
//   EXPECT_EQ(service.m_index.size(), 2);
// }

// TEST(JsonParserEngine, escapedQuotes) {
//   JsonParserEngine service{};
//   service.loadFile("src/testdata/escapedQuotes.json");
//   service.createIndexAndParse();
//   service.closeFile();
//
//   EXPECT_EQ(service.m_index.size(), 2);
// }

// TEST(JsonParserEngine, largeMixedArray) {
//   JsonParserEngine service{};
//   service.loadFile("src/testdata/largeMixedArray.json");
//   service.createIndexAndParse();
//   service.closeFile();
//
//   EXPECT_EQ(service.m_index.size(), 6); // TODO largeMixedArray
// }

// TEST(JsonParserEngine, nested) {
//   JsonParserEngine service{};
//   service.loadFile("src/testdata/nested.json");
//   service.createIndexAndParse();
//   service.closeFile();
//
//   EXPECT_EQ(service.m_index.size(), 1);
// }
//
// TEST(JsonParserEngine, stringsWithComma) {
//   JsonParserEngine service{};
//   service.loadFile("src/testdata/stringsWithComma.json");
//   service.createIndexAndParse();
//   service.closeFile();
//
//   EXPECT_EQ(service.m_index.size(), 3);
// }
//
// TEST(JsonParserEngine, veryNested) {
//   JsonParserEngine service{};
//   service.loadFile("src/testdata/veryNested.json");
//   service.createIndexAndParse();
//   service.closeFile();
//
//   EXPECT_EQ(service.m_index.size(), 1);
// }
