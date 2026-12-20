#include "GameCore/AI/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Lua/GameSignals.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameEffects/Instance.hpp"
#include "Localization/String.hpp"

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e4460
Instance::Instance() { Initialize(); }

// Linux XP2 RVA 0x28e4d50
bool Instance::IsSynchronousMultiplayer() const {
    return IsHotseat() || IsPlayByCloud();
}

} // namespace GameCore::Configuration::Game

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e46d0
Instance::~Instance() = default;

} // namespace GameCore::Configuration::Game

// Linux XP2 RVA 0x263da90
const GameCore::Configuration::Game::PlayerInstanceList & GameCore::Configuration::Game::Instance::GetPlayers() const { return m_aPlayerConfigurations; }

// Linux XP2 RVA 0x28e8a80
const GameCore::Configuration::Map::Instance & GameCore::Configuration::Game::Instance::GetMapConfiguration() const { return m_kMapConfiguration; }

// Linux XP2 RVA 0x2003e70
const GameCore::Configuration::Game::PlayerIDList & GameCore::Configuration::Game::Instance::GetParticipantsIDs() const { return m_aParticipantIDs; }

// Linux XP2 RVA 0x2792270
const GameCore::Configuration::Game::PlayerList & GameCore::Configuration::Game::Instance::GetParticipants() const { return m_aParticipants; }

// Linux XP2 RVA 0x263d830
GameCore::Configuration::Game::PlayerInstanceList & GameCore::Configuration::Game::Instance::EditPlayers() { return m_aPlayerConfigurations; }

// Linux XP2 RVA 0x28eabf0
GameCore::Configuration::Map::Instance & GameCore::Configuration::Game::Instance::EditMapConfiguration() { return m_kMapConfiguration; }
