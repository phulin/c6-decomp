#pragma once

namespace GameCore::Configuration::Map {

extern const Data::VariantKey Key_Map = Data::VariantManager::DefaultKeyCreator("MAP_ROOT");
extern const Data::VariantKey Key_MapName = Data::VariantManager::DefaultKeyCreator("MAP_NAME");
extern const Data::VariantKey Key_MapImportFilename = Data::VariantManager::DefaultKeyCreator("MAP_IMPORT_FILENAME");
extern const Data::VariantKey Key_IsWrapOn = Data::VariantManager::DefaultKeyCreator("MAP_WRAP_ON");
extern const Data::VariantKey Key_MapSize = Data::VariantManager::DefaultKeyCreator("MAP_SIZE");
extern const Data::VariantKey Key_IsRandomMapSize = Data::VariantManager::DefaultKeyCreator("IS_RANDOM_MAP_SIZE");
extern const Data::VariantKey Key_MapScript = Data::VariantManager::DefaultKeyCreator("MAP_SCRIPT");
extern const Data::VariantKey Key_IsRandomMapScript = Data::VariantManager::DefaultKeyCreator("IS_RANDOM_MAP_SCRIPT");
extern const Data::VariantKey Key_RandomSeed = Data::VariantManager::DefaultKeyCreator("RANDOM_SEED");
extern const Data::VariantKey Key_MinMajorPlayers = Data::VariantManager::DefaultKeyCreator("MAP_MIN_MAJOR_PLAYERS");
extern const Data::VariantKey Key_MaxMajorPlayers = Data::VariantManager::DefaultKeyCreator("MAP_MAX_MAJOR_PLAYERS");
extern const Data::VariantKey Key_MinMinorPlayers = Data::VariantManager::DefaultKeyCreator("MAP_MIN_MINOR_PLAYERS");
extern const Data::VariantKey Key_MaxMinorPlayers = Data::VariantManager::DefaultKeyCreator("MAP_MAX_MINOR_PLAYERS");
extern const Data::VariantKey Key_IsWorldBuilder = Data::VariantManager::DefaultKeyCreator("MAP_IS_WORLD_BUILDER");
extern const Data::VariantKey Key_MapTemperatureType = Data::VariantManager::DefaultKeyCreator("temperature");
extern const Data::VariantKey Key_StartingTemperatureAverageValue = Data::VariantManager::DefaultKeyCreator("StartingTemperatureAverageValue");
extern const Data::VariantKey Key_MinFloodplainSize = Data::VariantManager::DefaultKeyCreator("MAP_MIN_FLOODPLAIN_SIZE");
extern const Data::VariantKey Key_MaxFloodplainSize = Data::VariantManager::DefaultKeyCreator("MAP_MAX_FLOODPLAIN_SIZE");

} // namespace GameCore::Configuration::Map
