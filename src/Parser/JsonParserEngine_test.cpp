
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

  auto firstItem = items[0];
  std::string_view universeLabel = service.key(firstItem);
  EXPECT_EQ(universeLabel, "universe");
  EXPECT_EQ(firstItem.type, JsonNode::Type::Object);

  //-1 is root
  EXPECT_EQ(firstItem.arrayIndex, -1);

  auto universe = service.expandNode(firstItem);

  // Galaxy array
  auto galaxyArr = universe[0];
  EXPECT_EQ(galaxyArr.type, JsonNode::Type::Array);
  std::string_view galaxyView = service.key(galaxyArr);
  EXPECT_EQ(galaxyView, "galaxies");

  // Metadata object
  auto metadataObj = universe[1];
  EXPECT_EQ(metadataObj.type, JsonNode::Type::Object);
  std::string_view metadataView = service.key(metadataObj);
  EXPECT_EQ(metadataView, "metadata");

  // metadata fields
  auto metadataFields = service.expandNode(metadataObj);
  EXPECT_EQ(metadataFields.size(), 3);

  // created at
  auto createdAt = metadataFields[0];
  EXPECT_EQ(createdAt.type, JsonNode::Type::Value);
  std::string_view createdAtKey = service.key(createdAt);
  EXPECT_EQ(createdAtKey, "created_at");

  std::string_view createdAtValue = service.value(createdAt);
  EXPECT_EQ(createdAtValue, "\"2026-04-19T12:00:00Z\"");

  // version
  auto version = metadataFields[1];
  EXPECT_EQ(version.type, JsonNode::Type::Value);
  std::string_view versionKey = service.key(version);
  EXPECT_EQ(versionKey, "version");

  std::string_view versionValue = service.value(version);
  EXPECT_EQ(versionValue, "1");

  auto flagObject = metadataFields[2];
  EXPECT_EQ(flagObject.type, JsonNode::Type::Object);
  std::string_view flagKey = service.key(flagObject);
  EXPECT_EQ(flagKey, "flags");

  auto flagFields = service.expandNode(flagObject);
  EXPECT_EQ(flagFields.size(), 3);

  auto active = flagFields[0];
  EXPECT_EQ(active.type, JsonNode::Type::Value);
  std::string_view activeKey = service.key(active);
  EXPECT_EQ(activeKey, "active");

  auto archived = flagFields[1];
  EXPECT_EQ(archived.type, JsonNode::Type::Value);
  std::string_view archivedKey = service.key(archived);
  EXPECT_EQ(archivedKey, "archived");

  auto experimentField = flagFields[2];
  EXPECT_EQ(experimentField.type, JsonNode::Type::Object);
  std::string_view experimentKey = service.key(experimentField);
  EXPECT_EQ(experimentKey, "experimental");

  auto experimentNode = service.expandNode(experimentField);
  auto featureA = experimentNode[0];
  EXPECT_EQ(featureA.type, JsonNode::Type::Object);
  std::string_view featureAKey = service.key(featureA);
  EXPECT_EQ(featureAKey, "featureA");

  service.closeFile();
}
