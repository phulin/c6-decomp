#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::Serializer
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
}
#endif // XP2 scaffold
