#include "GameCore/AI/Functions.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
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
#include "GameCore/Configuration/Game/Instance.hpp"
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
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameEffects/Instance.hpp"

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28ec200
bool Instance::IsInUse() const {
    return IsPossibleParticipant() || IsObserver();
}

} // namespace GameCore::Configuration::Player

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28ead70
Instance::Instance() = default;

} // namespace GameCore::Configuration::Player

// Linux XP2 RVA 0x263d860
GameCore::PlayerTypes GameCore::Configuration::Player::Instance::GetID() const { return m_eID; }
