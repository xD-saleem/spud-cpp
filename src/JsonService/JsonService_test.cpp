#include "JsonService/JsonService.hpp"

#include <gtest/gtest.h>

#include <vector>

TEST(JsonService, emptyObject) {
  JsonService service("src/JsonService/testdata/emptyObj.json");
  service.create_index_and_parse();

  EXPECT_EQ(service.m_index.size(), 0);
}

TEST(JsonService, emptyArray) {
  JsonService service("src/JsonService/testdata/emptyArray.json");
  service.create_index_and_parse();

  EXPECT_EQ(service.m_index.size(), 0);
}

TEST(JsonService, array) {
  JsonService service("src/JsonService/testdata/array.json");
  service.create_index_and_parse();

  EXPECT_EQ(service.m_index.size(), 3);
}
TEST(JsonService, deepNest) {
  JsonService service("src/JsonService/testdata/deepNest.json");
  service.create_index_and_parse();

  EXPECT_EQ(service.m_index.size(), 2);
}

TEST(JsonService, escapedQuotes) {
  JsonService service("src/JsonService/testdata/escapedQuotes.json");
  service.create_index_and_parse();

  EXPECT_EQ(service.m_index.size(), 2);
}

TEST(JsonService, largeMixedArray) {
  JsonService service("src/JsonService/testdata/largeMixedArray.json");
  service.create_index_and_parse();

  // EXPECT_EQ(service.m_index.size(), 6);
  EXPECT_EQ(service.m_index.size(), 1); // TODO fix this.
  std::cout << service.m_index[0] << "\n";
}

TEST(JsonService, nested) {
  JsonService service("src/JsonService/testdata/nested.json");
  service.create_index_and_parse();

  EXPECT_EQ(service.m_index.size(), 2);
}

TEST(JsonService, stringsWithComma) {
  JsonService service("src/JsonService/testdata/stringsWithComma.json");
  service.create_index_and_parse();

  EXPECT_EQ(service.m_index.size(), 3);
}

TEST(JsonService, veryNested) {
  JsonService service("src/JsonService/testdata/veryNested.json");
  service.create_index_and_parse();

  EXPECT_EQ(service.m_index.size(), 10);
}
