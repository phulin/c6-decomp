#include "GameCore/Context/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Achievements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Lua/GameSignals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Tutorial/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"
#include "GameEffects/DatabaseWriter.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"

// Linux XP2 RVA 0x290c910
bool GameCore::Context::Instance::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::Context {

// Linux XP2 RVA 0x290c920
::Database::IDatabaseConnection1 * Instance::GetConfigurationDatabase() {
    return m_pConfigurationDatabase.get();
}

// Linux XP2 RVA 0x290c930
::Database::IDatabaseConnection1 * Instance::GetGameplayDatabase() {
    return m_pGameplayDatabase.get();
}

// Linux XP2 RVA 0x290c9b0
const GameCore::Definition::Repository * Instance::GetDefinitions() const {
    return m_pkDefinitions.get();
}

// Linux XP2 RVA 0x290c9e0
const GameCore::Tag::Repository * Instance::GetTags() const {
    return m_pkTags.get();
}

// Linux XP2 RVA 0x290d590
GameCore::Tutorial::Instance * Instance::CreateTutorial() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x271, 51, 0) Tutorial::Instance(this);
}

// Linux XP2 RVA 0x290d610
GameCore::Scripting::Manager * Instance::CreateScriptingManager() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x277, 51, 0) GameCore::Scripting::Manager;
}

// Linux XP2 RVA 0x290d680
GameCore::WorldBuilder::Manager * Instance::CreateWorldBuilderManager() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x27d, 51, 0) WorldBuilder::Manager;
}

// Linux XP2 RVA 0x290d880
GameCore::Tuner::Manager & Instance::GetTuner() {
    return m_kTuner;
}

} // namespace GameCore::Context

// Linux XP2 RVA 0x263d890
GameCore::Configuration::Game::Instance & GameCore::Context::Instance::EditConfiguration() { return m_kConfiguration; }

// Linux XP2 RVA 0x2906890
GameCore::Game::Instance * GameCore::Context::Instance::GetGame() { return m_pkGame; }

// Linux XP2 RVA 0x2da4dd0
GameCore::Tutorial::Instance * GameCore::Context::Instance::GetTutorial() { return m_pkTutorial; }

// Linux XP2 RVA 0x290bbe0
bool GameCore::Context::Instance::IsLoading() const { return m_bIsLoading; }

// Linux XP2 RVA 0x290d7f0
void GameCore::Context::Instance::SetLoadingState(bool value) { this->m_bIsLoading = value; }

// Linux XP2 RVA 0x290d760
void GameCore::Context::Instance::RegisterComponents(uint) {}

namespace GameCore::Context {

// Linux XP2 RVA 0x24264d0
const GameCore::Configuration::Game::Instance & Instance::GetConfiguration() {
    return m_kConfiguration;
}

// Linux XP2 RVA 0x290c9c0
const GameCore::Game::Capabilities::Manager * Instance::GetCapabilities() const {
    return m_pkCapabilities.get();
}

// Linux XP2 RVA 0x290c9d0
GameCore::Game::Capabilities::Manager * Instance::EditCapabilities() {
    return m_pkCapabilities.get();
}

} // namespace GameCore::Context
