#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseConnection1; }
namespace GameCore::Configuration::Game { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Configuration_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Manager.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_IOPath.h"

namespace GameCore::WorldBuilder {

class Manager {
    bool m_bIsUnserializing;
    bool m_bIsGenerating;
    bool m_bIsMod;
    bool m_bIsAdvancedMode;
    ::Types::GUID m_ID;
    GameCore::PlayerTypes m_eVisibilityPreviewPlayer;
    GameCore::WorldBuilder::Player::Manager m_kPlayerManager;
    GameCore::WorldBuilder::Unit::Manager m_kUnitManager;
    GameCore::WorldBuilder::City::Manager m_kCityManager;
    GameCore::WorldBuilder::Map::Manager m_kMapManager;
    GameCore::WorldBuilder::Mod::Manager m_kModManager;
    GameCore::WorldBuilder::Command::Manager m_kCommandManager;
    GameCore::WorldBuilder::Configuration::Manager m_kConfigurationManager;
public:
    // XP2 declaration 0x2d5dfc0
    Manager();
    Manager(const GameCore::WorldBuilder::Manager &);
    GameCore::WorldBuilder::Manager & operator=(const GameCore::WorldBuilder::Manager &);
    // XP2 declaration 0x290d890
    ~Manager() = default;
    // XP2 declaration 0x2d5e0e0
    void Initialize();
    // XP2 declaration 0x2d5e170
    void Uninitialize();
    // XP2 declaration 0x2d5e1f0
    void StartupGame();
    // XP2 declaration 0x2d5e180
    void ShutdownGame();
    // XP2 declaration 0x2d5e250
    bool IsActive() const;
    // XP2 declaration 0x2d5ea40
    bool IsUnserializing() const;
    // XP2 declaration 0x2d5ea50
    bool IsGenerating() const;
    // XP2 declaration 0x2d5e200
    bool IsMod() const;
    // XP2 declaration 0x2d5e210
    void SetMod(bool bState);
    // XP2 declaration 0x2d5e220
    bool IsAdvancedMode() const;
    // XP2 declaration 0x2d5e230
    void SetAdvancedMode(bool bNewValue);
    // XP2 declaration 0x2d5e240
    const ::Types::GUID & GetID() const;
    // XP2 declaration 0x2d5e160
    void SetID(::Types::GUID & kID);
    // XP2 declaration 0x2d414b0
    GameCore::WorldBuilder::Player::Manager & GetPlayerManager();
    // XP2 declaration 0x2d41710
    GameCore::WorldBuilder::Unit::Manager & GetUnitManager();
    // XP2 declaration 0x2d41970
    GameCore::WorldBuilder::City::Manager & GetCityManager();
    // XP2 declaration 0x2d41bd0
    GameCore::WorldBuilder::Map::Manager & GetMapManager();
    // XP2 declaration 0x2d420a0
    GameCore::WorldBuilder::Command::Manager & GetCommandManager();
    // XP2 declaration 0x2d41e30
    GameCore::WorldBuilder::Mod::Manager & GetModManager();
    // XP2 declaration 0x2d42090
    GameCore::WorldBuilder::Configuration::Manager & GetConfigurationManager();
    // XP2 declaration 0x2d5e270
    ::Database::IDatabaseConnection1 * CreateSerializationDatabase(const ::Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode);
    // XP2 declaration 0x2d5e2f0
    ::Database::IDatabaseConnection1 * OpenSerializationDatabase(const ::Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode);
    // XP2 declaration 0x2d5e9f0
    ::Database::IDatabaseConnection1 * GetSerializationDatabase();
    // XP2 declaration 0x2d5e350
    bool ReadFromSerializationDatabase();
    // XP2 declaration 0x2d5e4f0
    bool ReadGameStateFromSerializationDatabase();
    // XP2 declaration 0x2d5e5a0
    bool ReadConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2d5e5e0
    bool ReadRequiredConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2d5e620
    bool ResolvePlayerRemapping(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2d5e960
    bool WriteToSerializationDatabase();
    // XP2 declaration 0x2d5e2d0
    void CloseSerializationDatabase();
    // XP2 declaration 0x2d5ea20
    void PreSave();
    // XP2 declaration 0x2d5ea60
    void SetVisibilityPreviewPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d420b0
    void ClearVisibilityPreviewPlayer();
    // XP2 declaration 0x2d5ea90
    void OnVisibilityChanged(GameCore::PlayerTypes ePlayer, int iPlot, bool bRevealed);
    // XP2 declaration 0x2d5e6f0
    static bool GetBoolean(const char * pszValue);
    // XP2 declaration 0x2d5e4e0
    static GameCore::WorldBuilder::Manager & GetInstance();
private:
    // XP2 declaration 0x2d5e440
    bool ReadMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d5e730
    bool WriteMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d5e670
    bool ApplyMetaDataAttribute(const char * pszName, const char * pszValue);
};

// Linux XP2 RVA 0x2d420b0
inline void Manager::ClearVisibilityPreviewPlayer() {
    SetVisibilityPreviewPlayer(static_cast<GameCore::PlayerTypes>(-1));
}

// Linux XP2 RVA 0x2d42090
inline GameCore::WorldBuilder::Configuration::Manager & Manager::GetConfigurationManager() {
    return m_kConfigurationManager;
}

} // namespace GameCore::WorldBuilder

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Remapping.h"
namespace GameCore::WorldBuilder {
inline GameCore::WorldBuilder::City::Manager & Manager::GetCityManager() {
    return m_kCityManager;
}
}
namespace GameCore::WorldBuilder {
inline GameCore::WorldBuilder::Mod::Manager & Manager::GetModManager() {
    return m_kModManager;
}
}
namespace GameCore::WorldBuilder {
inline GameCore::WorldBuilder::Map::Manager & Manager::GetMapManager() {
    return m_kMapManager;
}
}
namespace GameCore::WorldBuilder {
inline GameCore::WorldBuilder::Command::Manager & Manager::GetCommandManager() {
    return m_kCommandManager;
}
}

namespace GameCore::Map { class Instance; }

namespace GameCore::WorldBuilder::Rivers {

void FixupRiverFlow(GameCore::Map::Instance& map);
void FixupRiverPlotOrdering(GameCore::Map::Instance& map);

} // namespace GameCore::WorldBuilder::Rivers
