#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Context {

class Instance {
public:
    // XP2 declaration 0x24264d0
    const GameCore::Configuration::Game::Instance & GetConfiguration();
    // XP2 declaration 0x263d890
    GameCore::Configuration::Game::Instance & EditConfiguration();
    // XP2 declaration 0x27226b0
    const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x2906890
    GameCore::Game::Instance * GetGame();
    // XP2 declaration 0x290c000
    Instance();
    // XP2 declaration 0x290c200
    // XP2 declaration 0x290c310
    virtual ~Instance();
    // XP2 declaration 0x290c320
    virtual bool Initialize();
    // XP2 declaration 0x290c460
    virtual void Uninitialize();
protected:
    // XP2 declaration 0x290c5d0
    void UnRegisterAutoArchiveTypes();
public:
    // XP2 declaration 0x290c910
    bool IsInitialized() const;
    // XP2 declaration 0x290c920
    Database::IDatabaseConnection1 * GetConfigurationDatabase();
    // XP2 declaration 0x290c930
    Database::IDatabaseConnection1 * GetGameplayDatabase();
    // XP2 declaration 0x290c940
    virtual bool InitializeDatabase(Database::IDatabaseConnection1 * db) const;
    // XP2 declaration 0x290c980
    virtual bool ValidateDatabase(Database::IDatabaseConnection1 * db) const;
    // XP2 declaration 0x290c9b0
    const GameCore::Definition::Repository * GetDefinitions() const;
    // XP2 declaration 0x290c9c0
    const GameCore::Game::Capabilities::Manager * GetCapabilities() const;
    // XP2 declaration 0x290c9d0
    GameCore::Game::Capabilities::Manager * EditCapabilities();
    // XP2 declaration 0x290c9e0
    const GameCore::Tag::Repository * GetTags() const;
    // XP2 declaration 0x290c9f0
    // DWARF: void SetConfiguration(const Data::TypedVariantMap & kSourceConfig);
    void SetConfiguration(const xp2::Type<"Data::TypedVariantMap"> & kSourceConfig);
    // XP2 declaration 0x290ca30
    // DWARF: virtual bool InitializeNewGame(const Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkResults);
    virtual bool InitializeNewGame(const xp2::Type<"Data::TypedVariantMap"> * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkResults);
    // XP2 declaration 0x290cd10
    GameCore::WorldBuilder::Manager & GetWorldBuilder();
    // XP2 declaration 0x290cd40
    virtual bool RestoreVisualState();
    // XP2 declaration 0x290cd60
    virtual bool InitializeVisualState();
    // XP2 declaration 0x290cda0
    virtual void StartupGame();
protected:
    // XP2 declaration 0x290cfc0
    void RegisterAutoArchiveTypes();
public:
    // XP2 declaration 0x290d380
    virtual void ShutdownGame();
protected:
    // XP2 declaration 0x290d510
    virtual GameCore::Game::Instance * CreateGame();
    // XP2 declaration 0x290d590
    virtual GameCore::Tutorial::Instance * CreateTutorial();
    // XP2 declaration 0x290d610
    virtual GameCore::Scripting::Manager * CreateScriptingManager();
    // XP2 declaration 0x290d680
    virtual GameCore::WorldBuilder::Manager * CreateWorldBuilderManager();
    // XP2 declaration 0x290d6f0
    virtual GameCore::Cache::Context::Instance * CreateCacheContext();
public:
    // XP2 declaration 0x290d880
    GameCore::Tuner::Manager & GetTuner();
    // XP2 declaration 0x2cb5190
    GameCore::Context::Achievements * EditAchievements();
    // XP2 declaration 0x2d4d8b0
    GameCore::Scripting::Manager & GetScripting();
    // XP2 declaration 0x2da4dd0
    GameCore::Tutorial::Instance * GetTutorial();
private:
    bool m_Initialized;  // 0x8
    xp2::Type<"std::__1::unique_ptr<GameCore::Context::Achievements, std::__1::default_delete<GameCore::Context::Achievements> >"> m_Achievements;  // 0x10
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseConnection1, std::__1::default_delete<Database::IDatabaseConnection1> >"> m_pConfigurationDatabase;  // 0x18
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseConnection1, std::__1::default_delete<Database::IDatabaseConnection1> >"> m_pGameplayDatabase;  // 0x20
    GameCore::Game::Instance * m_pkGame;  // 0x28
    xp2::Type<"std::__1::unique_ptr<GameCore::Definition::Repository, std::__1::default_delete<GameCore::Definition::Repository> >"> m_pkDefinitions;  // 0x30
    xp2::Type<"std::__1::unique_ptr<GameCore::Game::Capabilities::Manager, std::__1::default_delete<GameCore::Game::Capabilities::Manager> >"> m_pkCapabilities;  // 0x38
    xp2::Type<"std::__1::unique_ptr<GameCore::Tag::Repository, std::__1::default_delete<GameCore::Tag::Repository> >"> m_pkTags;  // 0x40
    GameCore::Game::GlobalParameters * m_pkParameters;  // 0x48
    GameCore::Reflection::ReflectionGroupList m_kReflectionTable;  // 0x50
    unsigned int m_uiReflectionID;  // 0x68
    xp2::Type<"GameCore::Reflection::ReflectionWriterManager"> m_kReflectionWriters;  // 0x80
    xp2::Type<"GameCore::Configuration::Game::Instance"> m_kConfiguration;  // 0xd40
    GameCore::Tutorial::Instance * m_pkTutorial;  // 0x19d8
    xp2::Type<"GameCore::Tuner::Manager"> m_kTuner;  // 0x19e0
    GameCore::Scripting::Manager * m_pkScriptingManager;  // 0x1a18
    GameCore::WorldBuilder::Manager * m_pkWorldBuilder;  // 0x1a20
    GameCore::Cache::Context::Instance * m_pkCacheContext;  // 0x1a28
    bool m_bIsLoading;  // 0x1a30
};

} // namespace xp2::GameCore::Context
