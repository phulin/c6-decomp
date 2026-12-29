#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Configuration::Game { class Instance; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace GameCore::Configuration::Game { class Instance; }
namespace GameCore::WorldBuilder::Mod { class LocalizationStringTable; }
namespace GameCore::WorldBuilder::Mod { class MapSettings; }
namespace GameCore::WorldBuilder::Mod { class MetaData; }
namespace GameCore::WorldBuilder::Mod { class WorldBuilderSettings; }

namespace GameCore::WorldBuilder::Mod {

// XP2 declaration 0x2d68620
const char * IntToString(char * pszBuffer, uint pszBufferSize, int iValue);
// XP2 declaration 0x2d68ff0
bool ReadModMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::WorldBuilder::Mod::MetaData & kMetaData);
// XP2 declaration 0x2d69250
bool ReadModSettings(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::WorldBuilder::Mod::MapSettings & kMapSettings);
// XP2 declaration 0x2d69450
bool ReadModText(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::WorldBuilder::Mod::LocalizationStringTable & kLanguageTable);
// XP2 declaration 0x2d68640
int StringToInt(const char * pszString);
// XP2 declaration 0x2d69610
bool WriteGameConfig(GameCore::WorldBuilder::IDatabasePtr pDatabase, const GameCore::Configuration::Game::Instance & rConfig);
// XP2 declaration 0x2d68660
bool WriteModMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::WorldBuilder::Mod::MetaData & kMetaData);
// XP2 declaration 0x2d68b80
bool WriteModSettings(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::WorldBuilder::Mod::MapSettings & kMapSettings, const GameCore::WorldBuilder::Mod::WorldBuilderSettings & kWBSettings);
// XP2 declaration 0x2d68e70
bool WriteModText(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::WorldBuilder::Mod::LocalizationStringTable & kStringTable);
// XP2 declaration 0x2d69520
bool WriteRequiredMods(GameCore::WorldBuilder::IDatabasePtr pDatabase, const GameCore::Configuration::Game::Instance & rConfig);

} // namespace GameCore::WorldBuilder::Mod
