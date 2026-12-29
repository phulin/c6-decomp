#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Configuration::Game { class Instance; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"

namespace GameCore::WorldBuilder::Map {

class Serializer {
public:
    // XP2 declaration 0x2d663a0
    static bool Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d66400
    static bool Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d66470
    static bool ReadConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2d66480
    static bool ReadRequiredConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2d66490
    static void ReadCityOwnership(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d66650
    static void ReadCityDependentAttributes(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
};

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::Configuration::Game { class Instance; }
namespace GameCore::Map { class Instance; }

namespace GameCore::WorldBuilder::Map {

// XP2 declaration 0x2d63370
bool ReadMap(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Map::Instance * pkMap);
// XP2 declaration 0x2d635a0
bool ReadMapConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Configuration::Game::Instance & kConfig);
// XP2 declaration 0x2d64bb0
bool ReadPlots(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Map::Instance * pkMap);
// XP2 declaration 0x2d65ec0
bool ReadStartPositions(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Map::Instance * pkMap);
// XP2 declaration 0x2d630a0
bool WriteMap(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::Map::Instance * pkMap);
// XP2 declaration 0x2d63700
bool WritePlots(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::Map::Instance * pkMap);
// XP2 declaration 0x2d65cd0
bool WriteStartPositions(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::Map::Instance * pkMap);

} // namespace GameCore::WorldBuilder::Map
