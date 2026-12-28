#pragma once
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Context/Instance.inl"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Tutorial/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/WorldBuilder/Manager.inl"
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
#include "FAutoVariableAccess.inl"
#include "FAutoArchiveFactory.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/DatabaseLogger.hpp"
#include "GameCore/IndexSerializer/Functions.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Game/Initializer.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityManager.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Achievements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Lua/GameSignals.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/DatabaseWriter.inl"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "Platform/Logging.hpp"
#include "Platform/Memory.hpp"
#include "Platform/String.hpp"
#include "GameCore/Reflection/ReflectionGroup.hpp"
#include "GameCore/Reflection/ReflectionWriterType.hpp"
#include "String/Buffer.inl"
#include "String/PaletteT.inl"
#include "Types/guid_t.hpp"
#include "Types/Functions.hpp"
namespace GameCore::Context {
inline GameCore::Tuner::Manager & Instance::GetTuner() {
    return m_kTuner;
}
}
inline void GameCore::Context::Instance::SetLoadingState(bool value) { this->m_bIsLoading = value; }
inline void GameCore::Context::Instance::RegisterComponents(uint) {}
#include "GameCore/Game/Capabilities/PlayerAllowances.hpp"
#include "GameCore/Game/Capabilities/Instance.hpp"
namespace GameCore::Context {
inline void Instance::StartupGame() {
    m_pkDefinitions.reset(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x20c, 51, 0) GameCore::Definition::Repository);
    m_pkCapabilities.reset(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x20d, 51, 0) GameCore::Game::Capabilities::Manager(m_pGameplayDatabase.get()));
    m_pkTags.reset(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x20e, 51, 0) GameCore::Tag::Repository(m_pGameplayDatabase.get()));
    m_pkDefinitions->Initialize(m_pGameplayDatabase.get());
    GameCore::IndexSerializer::Initialize();
    if (m_pkGame) return;
    m_pkGame = CreateGame();
    Globals::ms_pkCurrentGame = m_pkGame;
    GameCore::Rules::Manager::Create();
    m_pkGame->RegisterComponents();
    m_pkGame->CreateComponents();
    Globals::ms_pkParameters = &m_pkGame->GetParameters();
    GetWorldBuilder().Initialize();
    RegisterAutoArchiveTypes();
    m_pkTutorial = CreateTutorial();
    m_pkCacheContext = CreateCacheContext();
    m_pkCacheContext->Initialize(this);
    GetTuner().Initialize();
}
}
