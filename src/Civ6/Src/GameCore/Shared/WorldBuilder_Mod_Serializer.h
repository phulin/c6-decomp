#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Configuration::Game { class Instance; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::WorldBuilder::Mod {

class Serializer {
public:
    static const uint DBVersion = 3;
    // XP2 declaration 0x2d699c0
    static bool Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase, bool bIsFullMod);
    // XP2 declaration 0x2d69a40
    static bool Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d69860
    static bool ReadGameConfig(GameCore::WorldBuilder::IDatabasePtr pDatabase, ::Data::TypedVariantMap & rSettings);
    // XP2 declaration 0x2d699a0
    static bool ReadGameConfig(GameCore::WorldBuilder::IDatabasePtr pDatabase, GameCore::Configuration::Game::Instance & rConfigOut);
};

} // namespace GameCore::WorldBuilder::Mod
