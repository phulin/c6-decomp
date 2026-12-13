#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::Serializer
namespace GameCore::WorldBuilder::Player {
class Serializer {
public:
    // XP2 declaration 0x2d6fcd0
    static bool Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d6fe60
    static bool Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d6fd00
    static bool ReadGameStateAttributes(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d6fed0
    static bool ReadConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2d70540
    static bool ReadRequiredConfiguration(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2d70620
    static bool GetRemappingList(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::WorldBuilder::Player::Remapping::RemapList & kList);
    // XP2 declaration 0x2d708c0
    static int PlayerIDToSerializedID(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d708d0
    static GameCore::PlayerTypes SerializedIDToPlayerID(int id);
};
}
#endif // XP2 scaffold
