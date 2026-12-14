#pragma once

#include "xp2/types.hpp"

namespace GameCore::WorldBuilder::Mod {

class Serializer {
public:
    // XP2 declaration 0x2d69860
    // DWARF: static bool ReadGameConfig(GameCore::WorldBuilder::IDatabasePtr pDatabase, Data::TypedVariantMap & rSettings);
    static bool ReadGameConfig(GameCore::WorldBuilder::IDatabasePtr pDatabase, ::Data::TypedVariantMap & rSettings);
    // XP2 declaration 0x2d699a0
    static bool ReadGameConfig(GameCore::WorldBuilder::IDatabasePtr pDatabase, GameCore::Configuration::Game::Instance & rConfigOut);
    // XP2 declaration 0x2d699c0
    static bool Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase, bool bIsFullMod);
    // XP2 declaration 0x2d69a40
    static bool Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
private:
    static const unsigned int DBVersion = 3U;
};

} // namespace GameCore::WorldBuilder::Mod
