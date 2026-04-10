#include "JsonService/JsonService.hpp"

#include <gtest/gtest.h>

#include <vector>

// TEST(JsonService, emptyObject) {
//   JsonService service("src/JsonService/testdata/emptyObj.json");
//   auto level = service.create_index_and_parse();
//
//   EXPECT_EQ(level.size(), 1);
// }
//
// TEST(JsonService, emptyArray) {
//   JsonService service("src/JsonService/testdata/emptyArray.json");
//   auto level = service.create_index_and_parse();
//
//   EXPECT_EQ(level.size(), 0);
// }
//
// TEST(JsonService, array) {
//   JsonService service("src/JsonService/testdata/array.json");
//   auto level = service.create_index_and_parse();
//
//   EXPECT_EQ(level.size(), 3);
// }
//
// TEST(JsonService, deepNest) {
//   JsonService service("src/JsonService/testdata/deepNest.json");
//
//   auto level = service.create_index_and_parse();
//
//   EXPECT_EQ(level.size(), 2);
// }
//
// TEST(JsonService, escapedQuotes) {
//   JsonService service("src/JsonService/testdata/escapedQuotes.json");
//
//   auto level = service.create_index_and_parse();
//
//   EXPECT_EQ(level.size(), 2);
// }
//
// TEST(JsonService, largeMixedArray) {
//   JsonService service("src/JsonService/testdata/largeMixedArray.json");
//
//   auto level = service.create_index_and_parse();
//
//   EXPECT_EQ(level.size(), 6);
// }
//
// TEST(JsonService, nested) {
//   JsonService service("src/JsonService/testdata/nested.json");
//
//   auto level = service.create_index_and_parse();
//
//   EXPECT_EQ(level.size(), 1);
// }
//
// TEST(JsonService, stringsWithComma) {
//   JsonService service("src/JsonService/testdata/stringsWithComma.json");
//
//   auto level = service.create_index_and_parse();
//
//   EXPECT_EQ(level.size(), 3);
// }
//
// TEST(JsonService, emptyObjectSize) {
//   JsonService service("src/JsonService/testdata/emptyObj.json");
//
//   auto level = service.create_index_and_parse();
//
//   EXPECT_EQ(level.size(), 1);
// }
//
// TEST(JsonService, emptyArraySize) {
//   JsonService service("src/JsonService/testdata/emptyArray.json");
//
//   auto level = service.create_index_and_parse();
//
//   EXPECT_EQ(level.size(), 0);
// }
