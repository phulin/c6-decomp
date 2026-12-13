#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::Serializer
namespace GameCore::WorldBuilder::Mod {
class Serializer {
public:
    static const uint DBVersion = 3;
    // XP2 declaration 0x2d699c0
    static bool Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase, bool bIsFullMod);
    // XP2 declaration 0x2d69a40
    static bool Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d69860
    static bool ReadGameConfig(GameCore::WorldBuilder::IDatabasePtr pDatabase, Data::TypedVariantMap & rSettings);
    // XP2 declaration 0x2d699a0
    static bool ReadGameConfig(GameCore::WorldBuilder::IDatabasePtr pDatabase, GameCore::Configuration::Game::Instance & rConfigOut);
};
}
#endif // XP2 scaffold
