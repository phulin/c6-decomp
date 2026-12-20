#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityManager.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/Espionage.hpp"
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
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Lua/GameSignals.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Heroes.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/InitializationParameters.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Quests.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Scoring.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/TurnManager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameEffects/Instance.hpp"

// Linux XP2 RVA 0x2b30eb0
void GameCore::Player::Instance::InitializeCivilization() {
}

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe5110
const GameCore::AI::Diplomatic & Instance::GetDiplomaticAI() const {
    return *m_pkDiplomaticAi;
}

// Linux XP2 RVA 0x2020280
GameCore::AI::Diplomatic & Instance::GetDiplomaticAI() {
    return *m_pkDiplomaticAi;
}

// Linux XP2 RVA 0x20204a0
GameCore::AI::Homeland & Instance::GetHomelandAI() {
    return *m_pkHomelandAI;
}

// Linux XP2 RVA 0x2020570
GameCore::AI::Tactical & Instance::GetTacticalAI() {
    return *m_pkTacticalAI;
}

// Linux XP2 RVA 0x208ea40
const GameCore::Player::WMDs & Instance::GetWMDs() const {
    return *m_pkWMDs;
}

// Linux XP2 RVA 0x2421ef0
GameCore::Player::WMDs & Instance::EditWMDs() {
    return *m_pkWMDs;
}

// Linux XP2 RVA 0x24245b0
GameCore::Player::Heroes & Instance::EditHeroes() {
    if (!m_pkHeroes) throw std::logic_error("missing player heroes component");
    return *m_pkHeroes;
}

// Linux XP2 RVA 0x265a690
const GameCore::Player::Heroes & Instance::GetHeroes() const {
    if (!m_pkHeroes) throw std::logic_error("missing player heroes component");
    return *m_pkHeroes;
}

} // namespace GameCore::Player
