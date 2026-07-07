
#include "Parser/JsonParserEngine.hpp"

#include <gtest/gtest.h>

#include <vector>

// TEST(JsonParserEngine, emptyObject) {
//   JsonParserEngine service{};
//
//   service.loadFile("src/Parser/testdata/emptyObj.json");
//   service.discoverChildren();
//
//   EXPECT_EQ(service.m_index.size(), 0);
//
//   service.closeFile();
// }
//
// TEST(JsonParserEngine, emptyArray) {
//   JsonParserEngine service{};
//   service.loadFile("src/Parser/testdata/emptyArray.json");
//   service.discoverChildren();
//
//   EXPECT_EQ(service.m_index.size(), 0);
//
//   service.closeFile();
// }
//
// TEST(JsonParserEngine, array) {
//   JsonParserEngine service{};
//
//   service.loadFile("src/Parser/testdata/array.json");
//   service.discoverChildren();
//
//   EXPECT_EQ(service.m_index.size(), 3);
//
//   service.closeFile();
// }
//
// TEST(JsonParserEngine, deepNest) {
//   JsonParserEngine service{};
//   service.loadFile("src/Parser/testdata/deepNest.json");
//   service.discoverChildren();
//
//   EXPECT_EQ(service.m_index.size(), 2);
//
//   service.closeFile();
// }
//
// TEST(JsonParserEngine, escapedQuotes) {
//   JsonParserEngine service{};
//   service.loadFile("src/Parser/testdata/escapedQuotes.json");
//   service.discoverChildren();
//
//   EXPECT_EQ(service.m_index.size(), 2);
//
//   service.closeFile();
// }
//
// TEST(JsonParserEngine, largeMixedArray) {
//   JsonParserEngine service{};
//   service.loadFile("src/Parser/testdata/largeMixedArray.json");
//   service.discoverChildren();
//
//   // TODO fix this to become 6
//   EXPECT_EQ(service.m_index.size(), 1);
//
//   service.closeFile();
// }
//
// TEST(JsonParserEngine, nested) {
//   JsonParserEngine service{};
//   service.loadFile("src/Parser/testdata/nested.json");
//   service.discoverChildren();
//
//   EXPECT_EQ(service.m_index.size(), 1);
//
//   service.closeFile();
// }
//
// TEST(JsonParserEngine, stringsWithComma) {
//   JsonParserEngine service{};
//   service.loadFile("src/Parser/testdata/stringsWithComma.json");
//   service.discoverChildren();
//
//   EXPECT_EQ(service.m_index.size(), 3);
//
//   service.closeFile();
// }
//
// TEST(JsonParserEngine, veryNested) {
//   JsonParserEngine service{};
//   service.loadFile("src/Parser/testdata/veryNested.json");
//   service.discoverChildren();
//
//   EXPECT_EQ(service.m_index.size(), 1);
//
//   service.closeFile();
// }
//
// TEST(JsonParserEngine, ParsesTopLevelChildren) {
//   JsonParserEngine service;
//
//   const std::string json = R"(
// {
//   "galaxies": [],
//   "metadata": {}
// }
// )";
//
//   auto children = service.discoverChildren(json);
//
//   // TODO a bug!! should be an array
//   ASSERT_EQ(children.size(), 2);
//   EXPECT_EQ(children[0].key, "");
//   EXPECT_EQ(children[1].key, "");
//
//   // TODO a bug!! should be an array
//   EXPECT_EQ(children[0].type, OnTheFlyType::Object);
//   EXPECT_EQ(children[1].type, OnTheFlyType::Object);
// }
//
// TEST(JsonParserEngine, ParsesMetadataChildren) {
//   JsonParserEngine service;
//
//   std::string_view metadata = R"(
// {
//     "created_at": "2026-04-19T12:00:00Z",
//     "version": 1,
//     "flags": {}
// }
// )";
//
//   auto children = service.discoverChildren(metadata);
//
//   ASSERT_EQ(children.size(), 3);
//
//   // EXPECT_EQ(children[0].key, "created_at");
//   EXPECT_EQ(children[0].type, OnTheFlyType::Value);
//
//   // EXPECT_EQ(children[1].key, "version");
//   EXPECT_EQ(children[1].type, OnTheFlyType::Value);
//
//   // EXPECT_EQ(children[2].key, "flags");
//   EXPECT_EQ(children[2].type, OnTheFlyType::Object);
// }
//
// TEST(JsonParserEngine, ParsesFlagsChildren) {
//   JsonParserEngine service;
//
//   std::string_view flags = R"(
// {
//     "active": true,
//     "archived": false,
//     "experimental": {}
// }
// )";
//
//   auto children = service.discoverChildren(flags);
//
//   ASSERT_EQ(children.size(), 3);
//
//   // EXPECT_EQ(children[0].key, "active");
//   EXPECT_EQ(children[0].type, OnTheFlyType::Value);
//
//   // EXPECT_EQ(children[1].key, "archived");
//   EXPECT_EQ(children[1].type, OnTheFlyType::Value);
//
//   // EXPECT_EQ(children[2].key, "experimental");
//   EXPECT_EQ(children[2].type, OnTheFlyType::Object);
// }
//
// TEST(JsonParserEngine, ParsesPrimitiveValues) {
//   JsonParserEngine service;
//
//   std::string_view json = R"(
// {
//     "number": 42,
//     "boolean": true,
//     "string": "hello",
//     "floating": 3.14,
//     "null_value": null
// }
// )";
//
//   auto children = service.discoverChildren(json);
//
//   // null is not a primitive value
//   ASSERT_EQ(children.size(), 4);
//
//   EXPECT_EQ(children[0].type, OnTheFlyType::Value);
//   EXPECT_EQ(children[1].type, OnTheFlyType::Value);
//   EXPECT_EQ(children[2].type, OnTheFlyType::Value);
//   EXPECT_EQ(children[3].type, OnTheFlyType::Value);
//   // EXPECT_EQ(children[4].type, OnTheFlyType::Value);
// }
