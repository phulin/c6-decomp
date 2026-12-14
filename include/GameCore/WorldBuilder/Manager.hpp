#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/City/Manager.hpp"
#include "GameCore/WorldBuilder/Command/Manager.hpp"
#include "GameCore/WorldBuilder/Configuration/Manager.hpp"
#include "GameCore/WorldBuilder/Map/Manager.hpp"
#include "GameCore/WorldBuilder/Mod/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Manager.hpp"
#include "GameCore/WorldBuilder/SerializationDatabase.hpp"
#include "GameCore/WorldBuilder/Unit/Manager.hpp"

namespace GameCore::WorldBuilder {

class Manager {
public:
    ~Manager();
    inline static Manager* ms_pkInstance = nullptr;
    // XP2 declaration 0x2d414b0
    GameCore::WorldBuilder::Player::Manager & GetPlayerManager();
    // XP2 declaration 0x2d41710
    GameCore::WorldBuilder::Unit::Manager & GetUnitManager();
    GameCore::WorldBuilder::City::Manager & GetCityManager();
    // XP2 declaration 0x2d41bd0
    GameCore::WorldBuilder::Map::Manager & GetMapManager();
    GameCore::WorldBuilder::Mod::Manager & GetModManager();
    // XP2 declaration 0x2d42090
    GameCore::WorldBuilder::Configuration::Manager & GetConfigurationManager();
    GameCore::WorldBuilder::Command::Manager & GetCommandManager();
    // XP2 declaration 0x2d420b0
    void ClearVisibilityPreviewPlayer();
    Manager();
    // XP2 declaration 0x2d5e0e0
    void Initialize();
    // XP2 declaration 0x2d5e160
    void SetID(::Types::GUID & kID);
    // XP2 declaration 0x2d5e170
    void Uninitialize();
    // XP2 declaration 0x2d5e180
    void ShutdownGame();
    // XP2 declaration 0x2d5e1f0
    void StartupGame();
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
    // XP2 declaration 0x2d5e270
    // DWARF: Database::IDatabaseConnection1 * CreateSerializationDatabase(const ::Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode);
    Database::IDatabaseConnection1 * CreateSerializationDatabase(const ::Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode);
    // XP2 declaration 0x2d5e2d0
    void CloseSerializationDatabase();
    // XP2 declaration 0x2d5e2f0
    // DWARF: Database::IDatabaseConnection1 * OpenSerializationDatabase(const ::Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode);
    Database::IDatabaseConnection1 * OpenSerializationDatabase(const ::Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode);
    // XP2 declaration 0x2d5e350
    bool ReadFromSerializationDatabase();
private:
    // XP2 declaration 0x2d5e440
    bool ReadMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
public:
    static GameCore::WorldBuilder::Manager & GetInstance();
    // XP2 declaration 0x2d5e4f0
    bool ReadGameStateFromSerializationDatabase();
    // XP2 declaration 0x2d5e5a0
    bool ReadConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2d5e5e0
    bool ReadRequiredConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2d5e620
    bool ResolvePlayerRemapping(GameCore::Configuration::Game::Instance & kConfig);
private:
    // XP2 declaration 0x2d5e670
    bool ApplyMetaDataAttribute(const char * pszName, const char * pszValue);
public:
    // XP2 declaration 0x2d5e6f0
    static bool GetBoolean(const char * pszValue);
private:
    // XP2 declaration 0x2d5e730
    bool WriteMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
public:
    // XP2 declaration 0x2d5e960
    bool WriteToSerializationDatabase();
    // XP2 declaration 0x2d5e9f0
    Database::IDatabaseConnection1 * GetSerializationDatabase();
    // XP2 declaration 0x2d5ea20
    void PreSave();
    bool IsUnserializing() const;
    // XP2 declaration 0x2d5ea50
    bool IsGenerating() const;
    // XP2 declaration 0x2d5ea60
    void SetVisibilityPreviewPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d5ea90
    void OnVisibilityChanged(GameCore::PlayerTypes ePlayer, int iPlot, bool bRevealed);
private:
    bool m_bIsUnserializing;  // 0x0
    bool m_bIsGenerating;  // 0x1
    bool m_bIsMod;  // 0x2
    bool m_bIsAdvancedMode;  // 0x3
    ::Types::GUID m_ID;  // 0x4
    GameCore::PlayerTypes m_eVisibilityPreviewPlayer;  // 0x14
    GameCore::WorldBuilder::Player::Manager m_kPlayerManager;  // 0x18
    GameCore::WorldBuilder::Unit::Manager m_kUnitManager;  // 0x19
    GameCore::WorldBuilder::City::Manager m_kCityManager;  // 0x20
    GameCore::WorldBuilder::Map::Manager m_kMapManager;  // 0xf8
    GameCore::WorldBuilder::Mod::Manager m_kModManager;  // 0x188
    GameCore::WorldBuilder::Command::Manager m_kCommandManager;  // 0x220
    GameCore::WorldBuilder::Configuration::Manager m_kConfigurationManager;  // 0x258
};

} // namespace GameCore::WorldBuilder
