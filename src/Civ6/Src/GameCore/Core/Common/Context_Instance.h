#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace Database { class IDatabaseConnection1; }
namespace GameCore::Cache::Context { class Instance; }
namespace GameCore::Context { class Achievements; }
namespace GameCore::Definition { class Repository; }
namespace GameCore::Game::Capabilities { class Manager; }
namespace GameCore::Game { class GlobalParameters; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Interfaces { class IErrorResults1; }
namespace GameCore::Scripting { class Manager; }
namespace GameCore::Tag { class Repository; }
namespace GameCore::Tutorial { class Instance; }
namespace GameCore::WorldBuilder { class Manager; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Tuner_Manager.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Context {

class Instance {
protected:
    bool m_Initialized;
    std::unique_ptr<GameCore::Context::Achievements, std::default_delete<GameCore::Context::Achievements> > m_Achievements;
    std::unique_ptr<::Database::IDatabaseConnection1, std::default_delete<::Database::IDatabaseConnection1> > m_pConfigurationDatabase;
    std::unique_ptr<::Database::IDatabaseConnection1, std::default_delete<::Database::IDatabaseConnection1> > m_pGameplayDatabase;
    GameCore::Game::Instance * m_pkGame;
    std::unique_ptr<GameCore::Definition::Repository, std::default_delete<GameCore::Definition::Repository> > m_pkDefinitions;
    std::unique_ptr<GameCore::Game::Capabilities::Manager, std::default_delete<GameCore::Game::Capabilities::Manager> > m_pkCapabilities;
    std::unique_ptr<GameCore::Tag::Repository, std::default_delete<GameCore::Tag::Repository> > m_pkTags;
    GameCore::Game::GlobalParameters * m_pkParameters;
    GameCore::Reflection::ReflectionGroupList m_kReflectionTable;
    uint m_uiReflectionID;
    GameCore::Reflection::ReflectionWriterManager m_kReflectionWriters;
    GameCore::Configuration::Game::Instance m_kConfiguration;
    GameCore::Tutorial::Instance * m_pkTutorial;
    GameCore::Tuner::Manager m_kTuner;
    GameCore::Scripting::Manager * m_pkScriptingManager;
    GameCore::WorldBuilder::Manager * m_pkWorldBuilder;
    GameCore::Cache::Context::Instance * m_pkCacheContext;
    bool m_bIsLoading;
public:
    // XP2 declaration 0x290c000
    Instance();
    // XP2 declaration 0x290c200
    // XP2 declaration 0x290c310
    virtual ~Instance();
    // XP2 declaration 0x290c320
    virtual bool Initialize();
    // XP2 declaration 0x290c460
    virtual void Uninitialize();
    // XP2 declaration 0x290c910
    bool IsInitialized() const;
    // XP2 declaration 0x290c930
    ::Database::IDatabaseConnection1 * GetGameplayDatabase();
    // XP2 declaration 0x290c920
    ::Database::IDatabaseConnection1 * GetConfigurationDatabase();
    // XP2 declaration 0x290c940
    virtual bool InitializeDatabase(::Database::IDatabaseConnection1 * db) const;
    // XP2 declaration 0x290c980
    virtual bool ValidateDatabase(::Database::IDatabaseConnection1 * db) const;
    // XP2 declaration 0x290c9b0
    const GameCore::Definition::Repository * GetDefinitions() const;
    // XP2 declaration 0x290c9c0
    const GameCore::Game::Capabilities::Manager * GetCapabilities() const;
    // XP2 declaration 0x290c9d0
    GameCore::Game::Capabilities::Manager * EditCapabilities();
    // XP2 declaration 0x290c9e0
    const GameCore::Tag::Repository * GetTags() const;
    // XP2 declaration 0x290c9f0
    void SetConfiguration(const ::Data::TypedVariantMap & kSourceConfig);
    // XP2 declaration 0x263d890
    GameCore::Configuration::Game::Instance & EditConfiguration();
    // XP2 declaration 0x24264d0
    const GameCore::Configuration::Game::Instance & GetConfiguration();
    // XP2 declaration 0x290ca30
    virtual bool InitializeNewGame(const ::Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkResults);
    // XP2 declaration 0x290caa0
    virtual void InitializeExistingGame();
    // XP2 declaration 0x290caf0
    virtual void InitializeSyncRandomSeed(int iSeed);
    // XP2 declaration 0x290cd40
    virtual bool RestoreVisualState();
    // XP2 declaration 0x290cd60
    virtual bool InitializeVisualState();
    // XP2 declaration 0x290cda0
    virtual void StartupGame();
    // XP2 declaration 0x290d380
    virtual void ShutdownGame();
    // XP2 declaration 0x290cd80
    virtual void PostInitialize(bool bWasLoad);
    const GameCore::Context::Achievements * GetAchievements() const;
    // XP2 declaration 0x2cb5190
    GameCore::Context::Achievements * EditAchievements();
    // XP2 declaration 0x2906890
    GameCore::Game::Instance * GetGame();
    GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x27226b0
    const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x2da4dd0
    GameCore::Tutorial::Instance * GetTutorial();
    // XP2 declaration 0x290d880
    GameCore::Tuner::Manager & GetTuner();
    // XP2 declaration 0x2d4d8b0
    GameCore::Scripting::Manager & GetScripting();
    // XP2 declaration 0x290cd10
    GameCore::WorldBuilder::Manager & GetWorldBuilder();
    // XP2 declaration 0x290bbe0
    bool IsLoading() const;
    // XP2 declaration 0x290d7f0
    void SetLoadingState(bool bState);
    // XP2 declaration 0x290d760
    virtual void RegisterComponents(uint uiParentComponentType);
    // XP2 declaration 0x290bca0
    virtual GameCore::Serializer::Result Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x290bbf0
    virtual GameCore::Serializer::Result Write(::Serialization::OStream & saveTo) const;
    virtual ::Types::GUID GetDLLGUID() const = 0;
    virtual const char * GetDLLVersion() const = 0;
    virtual void GetSerializationVersion(uint *, uint *, const char **) const = 0;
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
    // XP2 declaration 0x290bde0
    virtual void MakeMetaData(::Data::TypedVariantMap & kMetaData) const;
    // XP2 declaration 0x290bf00
    virtual GameCore::Serializer::Result ReadMetaData(const ::Data::TypedVariantMap & kMetaData);
    // XP2 declaration 0x290cfc0
    void RegisterAutoArchiveTypes();
    // XP2 declaration 0x290c5d0
    void UnRegisterAutoArchiveTypes();
};

// Linux XP2 RVA 0x24264d0
inline const GameCore::Configuration::Game::Instance & Instance::GetConfiguration() {
    return m_kConfiguration;
}

} // namespace GameCore::Context

inline GameCore::Configuration::Game::Instance & GameCore::Context::Instance::EditConfiguration() { return m_kConfiguration; }
inline GameCore::Game::Instance * GameCore::Context::Instance::GetGame() { return m_pkGame; }
inline GameCore::Tutorial::Instance * GameCore::Context::Instance::GetTutorial() { return m_pkTutorial; }
inline bool GameCore::Context::Instance::IsLoading() const { return m_bIsLoading; }
namespace GameCore::Context {
inline const GameCore::Game::Instance* Instance::GetGame() const {
    return m_pkGame;
}
}
namespace GameCore::Context {
inline GameCore::Scripting::Manager& Instance::GetScripting() {
    return *m_pkScriptingManager;
}
}
namespace GameCore::Context {
inline GameCore::Tuner::Manager & Instance::GetTuner() {
    return m_kTuner;
}
}
inline void GameCore::Context::Instance::SetLoadingState(bool value) { this->m_bIsLoading = value; }

#ifdef _MSC_VER
namespace GameCore::Context {

inline Achievements* Instance::EditAchievements() { return m_Achievements.get(); }

} // namespace GameCore::Context
#endif
