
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

  EXPECT_EQ(items[0].path, "$[0]");
  EXPECT_EQ(items[1].path, "$[1]");
  EXPECT_EQ(items[2].path, "$[2]");

  EXPECT_EQ(items.size(), 3);

  service.closeFile();
}

TEST(JsonParserEngine, deepNest) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/deepNest.json");

  auto items = service.discoverRoots();
  EXPECT_EQ(items[0].path, "$[0]");
  EXPECT_EQ(items[1].path, "$[1]");

  EXPECT_EQ(items.size(), 2);

  service.closeFile();
}

TEST(JsonParserEngine, escapedQuotes) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/escapedQuotes.json");

  auto items = service.discoverRoots();

  EXPECT_EQ(items[0].path, "$[0]");
  EXPECT_EQ(items[1].path, "$[1]");

  EXPECT_EQ(items.size(), 2);

  service.closeFile();
}

TEST(JsonParserEngine, largeMixedArray) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/largeMixedArray.json");

  auto items = service.discoverRoots();

  for (size_t index = 0; index < items.size(); ++index) {
    EXPECT_EQ(items[index].path, "$[" + std::to_string(index) + "]");
  }

  EXPECT_EQ(items.size(), 6);

  service.closeFile();
}

TEST(JsonParserEngine, nested) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/nested.json");

  auto items = service.discoverRoots();
  EXPECT_EQ(items.size(), 2);

  EXPECT_EQ(items[0].path, "$.store");
  EXPECT_EQ(items[1].path, "$.items");

  service.closeFile();
}

TEST(JsonParserEngine, stringsWithComma) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/stringsWithComma.json");

  auto items = service.discoverRoots();
  EXPECT_EQ(items.size(), 3);

  for (size_t index = 0; index < items.size(); ++index) {
    EXPECT_EQ(items[index].path, "$[" + std::to_string(index) + "]");
  }

  service.closeFile();
}

TEST(JsonParserEngine, FullAutomateTest) {
  JsonParserEngine service{};
  service.loadFile("src/Parser/testdata/veryNested.json");

  // ===========================================================================
  // Root: universe
  // ===========================================================================

  auto roots = service.discoverRoots();
  ASSERT_EQ(roots.size(), 1);

  auto universeNode = roots[0];

  EXPECT_EQ(universeNode.type, JsonNode::Type::Object);
  EXPECT_EQ(universeNode.path, "$.universe");
  EXPECT_EQ(universeNode.arrayIndex, -1);

  EXPECT_EQ(service.key(universeNode), "universe");

  auto universeFields = service.expandNode(universeNode);
  ASSERT_EQ(universeFields.size(), 2);

  EXPECT_EQ(universeFields[0].path, "$.universe.galaxies");
  EXPECT_EQ(universeFields[1].path, "$.universe.metadata");

  // ===========================================================================
  // Universe: galaxies
  // ===========================================================================

  auto galaxiesNode = universeFields[0];

  EXPECT_EQ(galaxiesNode.type, JsonNode::Type::Array);

  EXPECT_EQ(galaxiesNode.path, "$.universe.galaxies");
  EXPECT_EQ(service.key(galaxiesNode), "galaxies");

  auto galaxies = service.expandNode(galaxiesNode);

  ASSERT_EQ(galaxies.size(), 1);
  EXPECT_EQ(galaxies[0].path, "$.universe.galaxies[0]");

  // ---------------------------------------------------------------------------
  // Galaxies[0]: Milky Way
  // ---------------------------------------------------------------------------

  auto milkyWayNode = galaxies[0];

  EXPECT_EQ(milkyWayNode.type, JsonNode::Type::Object);
  EXPECT_EQ(milkyWayNode.arrayIndex, 0);
  EXPECT_EQ(milkyWayNode.path, "$.universe.galaxies[0]");

  auto milkyWayFields = service.expandNode(milkyWayNode);
  ASSERT_EQ(milkyWayFields.size(), 2);

  EXPECT_EQ(milkyWayFields[0].path, "$.universe.galaxies[0].name");
  EXPECT_EQ(milkyWayFields[1].path, "$.universe.galaxies[0].systems");

  // Milky Way: name
  auto galaxyNameNode = milkyWayFields[0];
  EXPECT_EQ(galaxyNameNode.type, JsonNode::Type::Value);
  EXPECT_EQ(galaxyNameNode.path, "$.universe.galaxies[0].name");

  EXPECT_EQ(service.key(galaxyNameNode), "name");
  EXPECT_EQ(service.value(galaxyNameNode), "\"Milky Way\"");

  // Milky Way: systems
  auto systemsNode = milkyWayFields[1];

  EXPECT_EQ(systemsNode.type, JsonNode::Type::Array);
  EXPECT_EQ(systemsNode.path, "$.universe.galaxies[0].systems");
  EXPECT_EQ(service.key(systemsNode), "systems");

  auto systems = service.expandNode(systemsNode);

  EXPECT_EQ(systems[0].path, "$.universe.galaxies[0].systems[0]");
  ASSERT_EQ(systems.size(), 1);

  // ===========================================================================
  // Systems[0]: Solar System
  // ===========================================================================

  auto solarSystemNode = systems[0];
  EXPECT_EQ(solarSystemNode.type, JsonNode::Type::Object);
  EXPECT_EQ(solarSystemNode.arrayIndex, 0);
  EXPECT_EQ(solarSystemNode.path, "$.universe.galaxies[0].systems[0]");

  auto solarSystemFields = service.expandNode(solarSystemNode);
  ASSERT_EQ(solarSystemFields.size(), 2);

  // Solar System: name

  auto systemNameNode = solarSystemFields[0];

  EXPECT_EQ(systemNameNode.type, JsonNode::Type::Value);
  EXPECT_EQ(systemNameNode.path, "$.universe.galaxies[0].systems[0].name");
  EXPECT_EQ(service.key(systemNameNode), "name");
  EXPECT_EQ(service.value(systemNameNode), "\"Solar System\"");

  // Solar System: star

  auto starNode = solarSystemFields[1];

  EXPECT_EQ(starNode.type, JsonNode::Type::Object);
  EXPECT_EQ(service.key(starNode), "star");

  EXPECT_EQ(starNode.path, "$.universe.galaxies[0].systems[0].star");

  auto starFields = service.expandNode(starNode);
  ASSERT_EQ(starFields.size(), 2);

  // ===========================================================================
  // Star: Sun
  // ===========================================================================

  // Sun: name

  auto starNameNode = starFields[0];

  EXPECT_EQ(starNameNode.type, JsonNode::Type::Value);
  EXPECT_EQ(starNameNode.path, "$.universe.galaxies[0].systems[0].star.name");
  EXPECT_EQ(service.key(starNameNode), "name");
  EXPECT_EQ(service.value(starNameNode), "\"Sun\"");

  // Sun: planets

  auto planetsNode = starFields[1];

  EXPECT_EQ(planetsNode.type, JsonNode::Type::Array);

  EXPECT_EQ(planetsNode.path, "$.universe.galaxies[0].systems[0].star.planets");
  EXPECT_EQ(service.key(planetsNode), "planets");

  auto planets = service.expandNode(planetsNode);
  ASSERT_EQ(planets.size(), 1);
  EXPECT_EQ(planets[0].path,
            "$.universe.galaxies[0].systems[0].star.planets[0]");

  // ===========================================================================
  // Planets[0]: Earth
  // ===========================================================================

  auto earthNode = planets[0];

  EXPECT_EQ(earthNode.type, JsonNode::Type::Object);
  EXPECT_EQ(earthNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0]");
  EXPECT_EQ(earthNode.arrayIndex, 0);

  auto earthFields = service.expandNode(earthNode);
  ASSERT_EQ(earthFields.size(), 2);

  // Earth: name

  auto planetNameNode = earthFields[0];

  EXPECT_EQ(planetNameNode.type, JsonNode::Type::Value);
  EXPECT_EQ(planetNameNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].name");

  EXPECT_EQ(service.key(planetNameNode), "name");
  EXPECT_EQ(service.value(planetNameNode), "\"Earth\"");

  // Earth: continents

  auto continentsNode = earthFields[1];

  EXPECT_EQ(continentsNode.type, JsonNode::Type::Array);
  EXPECT_EQ(continentsNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents");
  EXPECT_EQ(service.key(continentsNode), "continents");

  auto continents = service.expandNode(continentsNode);
  ASSERT_EQ(continents.size(), 1);

  // ===========================================================================
  // Continents[0]: Europe
  // ===========================================================================

  auto europeNode = continents[0];

  EXPECT_EQ(europeNode.type, JsonNode::Type::Object);
  EXPECT_EQ(europeNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]");

  EXPECT_EQ(europeNode.arrayIndex, 0);

  auto europeFields = service.expandNode(europeNode);
  ASSERT_EQ(europeFields.size(), 2);

  // Europe: name

  auto continentNameNode = europeFields[0];

  EXPECT_EQ(continentNameNode.type, JsonNode::Type::Value);

  EXPECT_EQ(
      continentNameNode.path,
      "$.universe.galaxies[0].systems[0].star.planets[0].continents[0].name");

  EXPECT_EQ(service.key(continentNameNode), "name");
  EXPECT_EQ(service.value(continentNameNode), "\"Europe\"");

  // Europe: countries

  auto countriesNode = europeFields[1];

  EXPECT_EQ(countriesNode.type, JsonNode::Type::Array);

  EXPECT_EQ(countriesNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries");

  EXPECT_EQ(service.key(countriesNode), "countries");

  auto countries = service.expandNode(countriesNode);
  ASSERT_EQ(countries.size(), 1);

  // ===========================================================================
  // Countries[0]: UK
  // ===========================================================================

  auto ukNode = countries[0];

  EXPECT_EQ(ukNode.type, JsonNode::Type::Object);

  EXPECT_EQ(ukNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0]");

  EXPECT_EQ(ukNode.arrayIndex, 0);

  auto ukFields = service.expandNode(ukNode);
  ASSERT_EQ(ukFields.size(), 2);

  // UK: name

  auto countryNameNode = ukFields[0];

  EXPECT_EQ(countryNameNode.type, JsonNode::Type::Value);
  EXPECT_EQ(countryNameNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].name");

  EXPECT_EQ(service.key(countryNameNode), "name");
  EXPECT_EQ(service.value(countryNameNode), "\"UK\"");

  // UK: cities

  auto citiesNode = ukFields[1];

  EXPECT_EQ(citiesNode.type, JsonNode::Type::Array);
  EXPECT_EQ(citiesNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities");

  EXPECT_EQ(service.key(citiesNode), "cities");

  auto cities = service.expandNode(citiesNode);
  ASSERT_EQ(cities.size(), 1);

  // ===========================================================================
  // Cities[0]: London
  // ===========================================================================

  auto londonNode = cities[0];

  EXPECT_EQ(londonNode.type, JsonNode::Type::Object);
  EXPECT_EQ(londonNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0]");

  EXPECT_EQ(londonNode.arrayIndex, 0);

  auto londonFields = service.expandNode(londonNode);
  ASSERT_EQ(londonFields.size(), 2);

  // London: name

  auto cityNameNode = londonFields[0];

  EXPECT_EQ(cityNameNode.type, JsonNode::Type::Value);
  EXPECT_EQ(cityNameNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].name");

  EXPECT_EQ(service.key(cityNameNode), "name");
  EXPECT_EQ(service.value(cityNameNode), "\"London\"");

  // London: details

  auto detailsNode = londonFields[1];

  EXPECT_EQ(detailsNode.type, JsonNode::Type::Object);
  EXPECT_EQ(detailsNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details");

  EXPECT_EQ(service.key(detailsNode), "details");

  auto detailFields = service.expandNode(detailsNode);
  ASSERT_EQ(detailFields.size(), 3);

  // ===========================================================================
  // London details
  // ===========================================================================

  // London details: population

  auto populationNode = detailFields[0];

  EXPECT_EQ(populationNode.type, JsonNode::Type::Value);
  EXPECT_EQ(populationNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.population");

  EXPECT_EQ(service.key(populationNode), "population");
  EXPECT_EQ(service.value(populationNode), "9000000");

  // London details: coordinates

  auto coordinatesNode = detailFields[1];

  EXPECT_EQ(coordinatesNode.type, JsonNode::Type::Object);
  EXPECT_EQ(coordinatesNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.coordinates");

  EXPECT_EQ(service.key(coordinatesNode), "coordinates");

  auto coordinateFields = service.expandNode(coordinatesNode);
  ASSERT_EQ(coordinateFields.size(), 2);

  // Coordinates: latitude

  auto latitudeNode = coordinateFields[0];

  EXPECT_EQ(latitudeNode.type, JsonNode::Type::Value);
  EXPECT_EQ(latitudeNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.coordinates.lat");

  EXPECT_EQ(service.key(latitudeNode), "lat");
  EXPECT_EQ(service.value(latitudeNode), "51.5074");

  // Coordinates: longitude

  auto longitudeNode = coordinateFields[1];

  EXPECT_EQ(longitudeNode.type, JsonNode::Type::Value);
  EXPECT_EQ(longitudeNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.coordinates.lng");

  EXPECT_EQ(service.key(longitudeNode), "lng");
  EXPECT_EQ(service.value(longitudeNode), "-0.1278");

  // London details: landmarks

  auto landmarksNode = detailFields[2];

  EXPECT_EQ(landmarksNode.type, JsonNode::Type::Array);
  EXPECT_EQ(landmarksNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.landmarks");

  EXPECT_EQ(service.key(landmarksNode), "landmarks");

  auto landmarks = service.expandNode(landmarksNode);
  ASSERT_EQ(landmarks.size(), 2);

  // ===========================================================================
  // Landmarks[0]: Big Ben
  // ===========================================================================

  auto bigBenNode = landmarks[0];

  EXPECT_EQ(bigBenNode.type, JsonNode::Type::Object);
  EXPECT_EQ(bigBenNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.landmarks[0]");

  EXPECT_EQ(bigBenNode.arrayIndex, 0);

  auto bigBenFields = service.expandNode(bigBenNode);
  ASSERT_EQ(bigBenFields.size(), 2);

  // Big Ben: name

  auto bigBenNameNode = bigBenFields[0];

  EXPECT_EQ(bigBenNameNode.type, JsonNode::Type::Value);
  EXPECT_EQ(bigBenNameNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.landmarks[0].name");

  EXPECT_EQ(service.key(bigBenNameNode), "name");
  EXPECT_EQ(service.value(bigBenNameNode), "\"Big Ben\"");

  // Big Ben: metadata

  auto bigBenMetadataNode = bigBenFields[1];

  EXPECT_EQ(bigBenMetadataNode.type, JsonNode::Type::Object);
  EXPECT_EQ(bigBenMetadataNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.landmarks[0].metadata");

  EXPECT_EQ(service.key(bigBenMetadataNode), "metadata");

  auto bigBenMetadataFields = service.expandNode(bigBenMetadataNode);
  ASSERT_EQ(bigBenMetadataFields.size(), 2);

  // Big Ben metadata: type

  auto bigBenTypeNode = bigBenMetadataFields[0];

  EXPECT_EQ(bigBenTypeNode.type, JsonNode::Type::Value);
  EXPECT_EQ(bigBenTypeNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.landmarks[0].metadata.type");

  EXPECT_EQ(service.key(bigBenTypeNode), "type");
  EXPECT_EQ(service.value(bigBenTypeNode), "\"clock tower\"");

  // Big Ben metadata: visited

  auto bigBenVisitedNode = bigBenMetadataFields[1];

  EXPECT_EQ(bigBenVisitedNode.type, JsonNode::Type::Value);
  EXPECT_EQ(bigBenVisitedNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.landmarks[0].metadata.visited");

  EXPECT_EQ(service.key(bigBenVisitedNode), "visited");
  EXPECT_EQ(service.value(bigBenVisitedNode), "true");

  // ===========================================================================
  // Landmarks[1]: Tower Bridge
  // ===========================================================================

  auto towerBridgeNode = landmarks[1];

  EXPECT_EQ(towerBridgeNode.type, JsonNode::Type::Object);
  EXPECT_EQ(towerBridgeNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.landmarks[1]");

  EXPECT_EQ(towerBridgeNode.arrayIndex, 1);

  auto towerBridgeFields = service.expandNode(towerBridgeNode);
  ASSERT_EQ(towerBridgeFields.size(), 2);

  // Tower Bridge: name

  auto towerBridgeNameNode = towerBridgeFields[0];

  EXPECT_EQ(towerBridgeNameNode.type, JsonNode::Type::Value);
  EXPECT_EQ(towerBridgeNameNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.landmarks[1].name");

  EXPECT_EQ(service.key(towerBridgeNameNode), "name");
  EXPECT_EQ(service.value(towerBridgeNameNode), "\"Tower Bridge\"");

  // Tower Bridge: metadata

  auto towerBridgeMetadataNode = towerBridgeFields[1];

  EXPECT_EQ(towerBridgeMetadataNode.type, JsonNode::Type::Object);
  EXPECT_EQ(towerBridgeMetadataNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.landmarks[1].metadata");

  EXPECT_EQ(service.key(towerBridgeMetadataNode), "metadata");

  auto towerBridgeMetadataFields = service.expandNode(towerBridgeMetadataNode);
  ASSERT_EQ(towerBridgeMetadataFields.size(), 2);

  // Tower Bridge metadata: type

  auto towerBridgeTypeNode = towerBridgeMetadataFields[0];

  EXPECT_EQ(towerBridgeTypeNode.type, JsonNode::Type::Value);
  EXPECT_EQ(towerBridgeTypeNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.landmarks[1].metadata.type");

  EXPECT_EQ(service.key(towerBridgeTypeNode), "type");
  EXPECT_EQ(service.value(towerBridgeTypeNode), "\"bridge\"");

  // Tower Bridge metadata: visited

  auto towerBridgeVisitedNode = towerBridgeMetadataFields[1];

  EXPECT_EQ(towerBridgeVisitedNode.type, JsonNode::Type::Value);
  EXPECT_EQ(towerBridgeVisitedNode.path,
            "$.universe.galaxies[0].systems[0].star.planets[0].continents[0]."
            "countries[0].cities[0].details.landmarks[1].metadata.visited");

  EXPECT_EQ(service.key(towerBridgeVisitedNode), "visited");
  EXPECT_EQ(service.value(towerBridgeVisitedNode), "false");

  // ===========================================================================
  // Universe: metadata
  // ===========================================================================

  auto metadataNode = universeFields[1];

  EXPECT_EQ(metadataNode.type, JsonNode::Type::Object);
  EXPECT_EQ(metadataNode.path, "$.universe.metadata");

  EXPECT_EQ(service.key(metadataNode), "metadata");

  auto metadataFields = service.expandNode(metadataNode);
  ASSERT_EQ(metadataFields.size(), 3);

  // ---------------------------------------------------------------------------
  // Metadata: created_at
  // ---------------------------------------------------------------------------

  auto createdAtNode = metadataFields[0];

  EXPECT_EQ(createdAtNode.type, JsonNode::Type::Value);
  EXPECT_EQ(createdAtNode.path, "$.universe.metadata.created_at");

  EXPECT_EQ(service.key(createdAtNode), "created_at");
  EXPECT_EQ(service.value(createdAtNode), "\"2026-04-19T12:00:00Z\"");

  // ---------------------------------------------------------------------------
  // Metadata: version
  // ---------------------------------------------------------------------------

  auto versionNode = metadataFields[1];

  EXPECT_EQ(versionNode.type, JsonNode::Type::Value);
  EXPECT_EQ(versionNode.path, "$.universe.metadata.version");

  EXPECT_EQ(service.key(versionNode), "version");
  EXPECT_EQ(service.value(versionNode), "1");

  // ---------------------------------------------------------------------------
  // Metadata: flags
  // ---------------------------------------------------------------------------

  auto flagsNode = metadataFields[2];

  EXPECT_EQ(flagsNode.type, JsonNode::Type::Object);
  EXPECT_EQ(flagsNode.path, "$.universe.metadata.flags");

  EXPECT_EQ(service.key(flagsNode), "flags");

  auto flagFields = service.expandNode(flagsNode);
  ASSERT_EQ(flagFields.size(), 3);

  // ===========================================================================
  // Flags
  // ===========================================================================

  // Flags: active

  auto activeNode = flagFields[0];

  EXPECT_EQ(activeNode.type, JsonNode::Type::Value);
  EXPECT_EQ(activeNode.path, "$.universe.metadata.flags.active");
  EXPECT_EQ(service.key(activeNode), "active");
  EXPECT_EQ(service.value(activeNode), "true");

  // Flags: archived

  auto archivedNode = flagFields[1];

  EXPECT_EQ(archivedNode.type, JsonNode::Type::Value);
  EXPECT_EQ(archivedNode.path, "$.universe.metadata.flags.archived");

  EXPECT_EQ(service.key(archivedNode), "archived");
  EXPECT_EQ(service.value(archivedNode), "false");

  // Flags: experimental

  auto experimentalNode = flagFields[2];

  EXPECT_EQ(experimentalNode.type, JsonNode::Type::Object);
  EXPECT_EQ(experimentalNode.path, "$.universe.metadata.flags.experimental");

  EXPECT_EQ(service.key(experimentalNode), "experimental");

  auto experimentalFields = service.expandNode(experimentalNode);
  ASSERT_EQ(experimentalFields.size(), 1);

  // ===========================================================================
  // Experimental: featureA
  // ===========================================================================

  auto featureANode = experimentalFields[0];

  EXPECT_EQ(featureANode.type, JsonNode::Type::Object);
  EXPECT_EQ(featureANode.path,
            "$.universe.metadata.flags.experimental.featureA");

  EXPECT_EQ(service.key(featureANode), "featureA");

  auto featureAFields = service.expandNode(featureANode);
  ASSERT_EQ(featureAFields.size(), 2);

  // Feature A: enabled

  auto featureAEnabledNode = featureAFields[0];

  EXPECT_EQ(featureAEnabledNode.type, JsonNode::Type::Value);
  EXPECT_EQ(featureAEnabledNode.path,
            "$.universe.metadata.flags.experimental.featureA.enabled");
  EXPECT_EQ(service.key(featureAEnabledNode), "enabled");
  EXPECT_EQ(service.value(featureAEnabledNode), "true");

  // Feature A: config

  auto featureAConfigNode = featureAFields[1];

  EXPECT_EQ(featureAConfigNode.type, JsonNode::Type::Object);
  EXPECT_EQ(featureAConfigNode.path,
            "$.universe.metadata.flags.experimental.featureA.config");

  EXPECT_EQ(service.key(featureAConfigNode), "config");

  auto configFields = service.expandNode(featureAConfigNode);
  ASSERT_EQ(configFields.size(), 3);

  // ===========================================================================
  // Feature A config
  // ===========================================================================

  // Config: threshold

  auto thresholdNode = configFields[0];

  EXPECT_EQ(thresholdNode.type, JsonNode::Type::Value);
  EXPECT_EQ(thresholdNode.path,
            "$.universe.metadata.flags.experimental.featureA.config.threshold");
  EXPECT_EQ(service.key(thresholdNode), "threshold");
  EXPECT_EQ(service.value(thresholdNode), "0.75");

  // ---------------------------------------------------------------------------
  // Config: modes
  // ---------------------------------------------------------------------------

  auto modesNode = configFields[1];

  EXPECT_EQ(modesNode.type, JsonNode::Type::Array);
  EXPECT_EQ(modesNode.path,
            "$.universe.metadata.flags.experimental.featureA.config.modes");

  EXPECT_EQ(service.key(modesNode), "modes");

  auto modes = service.expandNode(modesNode);
  ASSERT_EQ(modes.size(), 2);

  // Modes[0]: auto

  auto autoModeNode = modes[0];

  EXPECT_EQ(autoModeNode.type, JsonNode::Type::Value);
  EXPECT_EQ(autoModeNode.path,
            "$.universe.metadata.flags.experimental.featureA.config.modes[0]");

  EXPECT_EQ(autoModeNode.arrayIndex, 0);
  EXPECT_EQ(service.value(autoModeNode), "\"auto\"");

  // Modes[1]: manual

  auto manualModeNode = modes[1];

  EXPECT_EQ(manualModeNode.type, JsonNode::Type::Value);
  EXPECT_EQ(manualModeNode.path,
            "$.universe.metadata.flags.experimental.featureA.config.modes[1]");

  EXPECT_EQ(manualModeNode.arrayIndex, 1);

  EXPECT_EQ(service.value(manualModeNode), "\"manual\"");

  // ---------------------------------------------------------------------------
  // Config: history
  // ---------------------------------------------------------------------------

  auto historyNode = configFields[2];

  EXPECT_EQ(historyNode.type, JsonNode::Type::Array);
  EXPECT_EQ(historyNode.path,
            "$.universe.metadata.flags.experimental.featureA.config.history");
  EXPECT_EQ(service.key(historyNode), "history");

  auto historyEntries = service.expandNode(historyNode);
  ASSERT_EQ(historyEntries.size(), 2);

  // ===========================================================================
  // History[0]
  // ===========================================================================

  auto firstHistoryNode = historyEntries[0];

  EXPECT_EQ(firstHistoryNode.type, JsonNode::Type::Object);
  EXPECT_EQ(
      firstHistoryNode.path,
      "$.universe.metadata.flags.experimental.featureA.config.history[0]");
  EXPECT_EQ(firstHistoryNode.arrayIndex, 0);

  auto firstHistoryFields = service.expandNode(firstHistoryNode);
  ASSERT_EQ(firstHistoryFields.size(), 2);

  // History[0]: timestamp

  auto firstTimestampNode = firstHistoryFields[0];

  EXPECT_EQ(firstTimestampNode.type, JsonNode::Type::Value);
  EXPECT_EQ(firstTimestampNode.path,
            "$.universe.metadata.flags.experimental.featureA.config.history[0]."
            "timestamp");
  EXPECT_EQ(service.key(firstTimestampNode), "timestamp");
  EXPECT_EQ(service.value(firstTimestampNode), "\"2026-01-01\"");

  // History[0]: value

  auto firstHistoryValueNode = firstHistoryFields[1];

  EXPECT_EQ(firstHistoryValueNode.type, JsonNode::Type::Value);
  EXPECT_EQ(firstHistoryValueNode.path,
            "$.universe.metadata.flags.experimental.featureA.config.history[0]."
            "value");

  EXPECT_EQ(service.key(firstHistoryValueNode), "value");
  EXPECT_EQ(service.value(firstHistoryValueNode), "0.5");

  // ===========================================================================
  // History[1]
  // ===========================================================================

  auto secondHistoryNode = historyEntries[1];

  EXPECT_EQ(secondHistoryNode.type, JsonNode::Type::Object);
  EXPECT_EQ(
      secondHistoryNode.path,
      "$.universe.metadata.flags.experimental.featureA.config.history[1]");
  EXPECT_EQ(secondHistoryNode.arrayIndex, 1);

  auto secondHistoryFields = service.expandNode(secondHistoryNode);
  ASSERT_EQ(secondHistoryFields.size(), 2);

  // History[1]: timestamp

  auto secondTimestampNode = secondHistoryFields[0];

  EXPECT_EQ(secondTimestampNode.type, JsonNode::Type::Value);
  EXPECT_EQ(secondTimestampNode.path,
            "$.universe.metadata.flags.experimental.featureA.config.history[1]."
            "timestamp");

  EXPECT_EQ(service.key(secondTimestampNode), "timestamp");
  EXPECT_EQ(service.value(secondTimestampNode), "\"2026-02-01\"");

  // History[1]: value

  auto secondHistoryValueNode = secondHistoryFields[1];

  EXPECT_EQ(secondHistoryValueNode.type, JsonNode::Type::Value);
  EXPECT_EQ(secondHistoryValueNode.path,
            "$.universe.metadata.flags.experimental.featureA.config.history[1]."
            "value");

  EXPECT_EQ(service.key(secondHistoryValueNode), "value");
  EXPECT_EQ(service.value(secondHistoryValueNode), "0.65");
  // ===========================================================================
  // Cleanup
  // ===========================================================================

  service.closeFile();
}
