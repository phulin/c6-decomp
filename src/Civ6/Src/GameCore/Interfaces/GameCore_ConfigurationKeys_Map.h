#pragma once

namespace GameCore::Configuration::Map {

Data::VariantKey Key_Map = Data::VariantManager::DefaultKeyCreator("MAP_ROOT");
Data::VariantKey Key_MapName = Data::VariantManager::DefaultKeyCreator("MAP_NAME");
Data::VariantKey Key_MapImportFilename = Data::VariantManager::DefaultKeyCreator("MAP_IMPORT_FILENAME");
Data::VariantKey Key_IsWrapOn = Data::VariantManager::DefaultKeyCreator("MAP_WRAP_ON");
Data::VariantKey Key_MapSize = Data::VariantManager::DefaultKeyCreator("MAP_SIZE");
Data::VariantKey Key_IsRandomMapSize = Data::VariantManager::DefaultKeyCreator("IS_RANDOM_MAP_SIZE");
Data::VariantKey Key_MapScript = Data::VariantManager::DefaultKeyCreator("MAP_SCRIPT");
Data::VariantKey Key_IsRandomMapScript = Data::VariantManager::DefaultKeyCreator("IS_RANDOM_MAP_SCRIPT");
Data::VariantKey Key_RandomSeed = Data::VariantManager::DefaultKeyCreator("RANDOM_SEED");
Data::VariantKey Key_MinMajorPlayers = Data::VariantManager::DefaultKeyCreator("MAP_MIN_MAJOR_PLAYERS");
Data::VariantKey Key_MaxMajorPlayers = Data::VariantManager::DefaultKeyCreator("MAP_MAX_MAJOR_PLAYERS");
Data::VariantKey Key_MinMinorPlayers = Data::VariantManager::DefaultKeyCreator("MAP_MIN_MINOR_PLAYERS");
Data::VariantKey Key_MaxMinorPlayers = Data::VariantManager::DefaultKeyCreator("MAP_MAX_MINOR_PLAYERS");
Data::VariantKey Key_IsWorldBuilder = Data::VariantManager::DefaultKeyCreator("MAP_IS_WORLD_BUILDER");
Data::VariantKey Key_MapTemperatureType = Data::VariantManager::DefaultKeyCreator("temperature");
Data::VariantKey Key_StartingTemperatureAverageValue = Data::VariantManager::DefaultKeyCreator("StartingTemperatureAverageValue");
Data::VariantKey Key_MinFloodplainSize = Data::VariantManager::DefaultKeyCreator("MAP_MIN_FLOODPLAIN_SIZE");
Data::VariantKey Key_MaxFloodplainSize = Data::VariantManager::DefaultKeyCreator("MAP_MAX_FLOODPLAIN_SIZE");

} // namespace GameCore::Configuration::Map
