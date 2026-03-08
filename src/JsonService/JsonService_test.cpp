
#include "JsonService/JsonService.hpp"

#include <gtest/gtest.h>

#include <fstream>
#include <iostream>
#include <vector>

std::vector<char> load_file(const std::string &path) {
  std::ifstream file(path, std::ios::binary | std::ios::ate);
  EXPECT_TRUE(file.is_open());

  auto size = file.tellg();
  file.seekg(0);

  std::vector<char> buffer(size);
  file.read(buffer.data(), size);
  return buffer;
}

TEST(JsonService, emptyObject) {
  auto buffer = load_file("src/JsonService/testdata/emptyObj.json");

  JsonService service;
  auto level = service.count_top_level_elements(buffer.data(), buffer.size());

  EXPECT_EQ(level, 0);
}

TEST(JsonService, emptyArray) {
  auto buffer = load_file("src/JsonService/testdata/emptyArray.json");

  JsonService service;
  auto level = service.count_top_level_elements(buffer.data(), buffer.size());

  EXPECT_EQ(level, 0);
}

TEST(JsonService, array) {
  auto buffer = load_file("src/JsonService/testdata/array.json");

  JsonService service;
  auto level = service.count_top_level_elements(buffer.data(), buffer.size());

  EXPECT_EQ(level, 3);
}

TEST(JsonService, deepNest) {
  auto buffer = load_file("src/JsonService/testdata/deepNest.json");

  JsonService service;
  auto level = service.count_top_level_elements(buffer.data(), buffer.size());

  EXPECT_EQ(level, 2);
}

TEST(JsonService, escapedQuotes) {
  auto buffer = load_file("src/JsonService/testdata/escapedQuotes.json");

  JsonService service;
  auto level = service.count_top_level_elements(buffer.data(), buffer.size());

  EXPECT_EQ(level, 2);
}

TEST(JsonService, largeMixedArray) {
  auto buffer = load_file("src/JsonService/testdata/largeMixedArray.json");

  JsonService service;
  auto level = service.count_top_level_elements(buffer.data(), buffer.size());

  EXPECT_EQ(level, 6);
}

TEST(JsonService, nested) {
  auto buffer = load_file("src/JsonService/testdata/nested.json");

  JsonService service;
  auto level = service.count_top_level_elements(buffer.data(), buffer.size());

  EXPECT_EQ(level, 2);
}

TEST(JsonService, stringsWithComma) {
  auto buffer = load_file("src/JsonService/testdata/stringsWithComma.json");

  JsonService service;
  auto level = service.count_top_level_elements(buffer.data(), buffer.size());

  EXPECT_EQ(level, 3);
}

TEST(JsonService, emptyObjectSize) {
  JsonService service;
  auto level =
      service.count_total_size("src/JsonService/testdata/emptyObj.json");

  EXPECT_EQ(level, 3);
}

TEST(JsonService, emptyArraySize) {
  JsonService service;
  auto level =
      service.count_total_size("src/JsonService/testdata/emptyArray.json");

  EXPECT_EQ(level, 3);
}

TEST(JsonService, arraySize) {
  JsonService service;
  auto level = service.count_total_size("src/JsonService/testdata/array.json");

  EXPECT_EQ(level, 42);
}

TEST(JsonService, deepNestSize) {
  JsonService service;
  auto level =
      service.count_total_size("src/JsonService/testdata/deepNest.json");

  EXPECT_EQ(level, 258);
}

TEST(JsonService, escapedQuotesSize) {
  JsonService service;
  auto level =
      service.count_total_size("src/JsonService/testdata/escapedQuotes.json");

  EXPECT_EQ(level, 94);
}

TEST(JsonService, largeMixedArraySize) {
  JsonService service;
  auto level =
      service.count_total_size("src/JsonService/testdata/largeMixedArray.json");

  EXPECT_EQ(level, 69);
}

TEST(JsonService, nestedSize) {
  JsonService service;
  auto level = service.count_total_size("src/JsonService/testdata/nested.json");

  EXPECT_EQ(level, 144);
}

TEST(JsonService, stringsWithCommaSize) {
  JsonService service;
  auto level = service.count_total_size(
      "src/JsonService/testdata/stringsWithComma.json");

  EXPECT_EQ(level, 102);
}
